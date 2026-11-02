#include <NFSMODSDK/Game.UC08/NativePatch.h>
#include <NFSMODSDK/Core/Diagnostics.h>
#include <NFSMODSDK/Game.UC08/NativeAbi.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <cstring>
#include <windows.h>
#include <tlhelp32.h>
#include <vector>

bool NFSMODSDK::UC08::PatchWord(std::uintptr_t address, std::uint32_t expected, std::uint32_t replacement)
{
    if (address % x86::WordSize)
    {
        return false;
    }
    DWORD old = 0;
    auto* target = reinterpret_cast<volatile LONG*>(address);
    if (!VirtualProtect(reinterpret_cast<void*>(address), x86::WordSize, PAGE_EXECUTE_READWRITE, &old))
    {
        return false;
    }
    const auto actual = static_cast<std::uint32_t>(
        InterlockedCompareExchange(target, static_cast<LONG>(replacement), static_cast<LONG>(expected)));
    DWORD ignored = 0;
    if (!VirtualProtect(reinterpret_cast<void*>(address), x86::WordSize, old, &ignored))
    {
        NFSMODSDK::LogMessage(NFSMODSDK::LogLevel::Error, "Failed to restore menu patch page protection.");
    }
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(address), x86::WordSize);
    return actual == expected;
}

bool NFSMODSDK::UC08::PatchPublishDisplacement(std::uintptr_t address, std::uint32_t expected, std::uint32_t replacement)
{
    // The real free-roam call's operand is unaligned. Prepare all handles and
    // page protection first, then stop other game threads for the byte write.
    // Do not allocate or log while threads may hold CRT/loader locks.
    struct Thread
    {
        HANDLE handle;
        bool suspended;
    };
    std::vector<Thread> threads;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    THREADENTRY32 entry{};
    entry.dwSize = sizeof(entry);
    bool ready = Thread32First(snapshot, &entry) != FALSE;
    if (ready)
    {
        do
        {
            if (entry.th32OwnerProcessID != GetCurrentProcessId() || entry.th32ThreadID == GetCurrentThreadId())
            {
                continue;
            }
            HANDLE handle = OpenThread(THREAD_SUSPEND_RESUME | THREAD_QUERY_INFORMATION, FALSE, entry.th32ThreadID);
            if (!handle)
            {
                if (GetLastError() == ERROR_INVALID_PARAMETER)
                {
                    continue; // Thread already exited.
                }
                ready = false;
                break;
            }
            threads.push_back({handle, false});
        } while (Thread32Next(snapshot, &entry));
        if (ready && GetLastError() != ERROR_NO_MORE_FILES)
        {
            ready = false;
        }
    }
    CloseHandle(snapshot);
    DWORD old = 0;
    void* target = reinterpret_cast<void*>(address);
    const bool writable = ready && VirtualProtect(target, x86::WordSize, PAGE_EXECUTE_READWRITE, &old);
    ready = writable;
    if (ready)
    {
        for (auto& thread : threads)
        {
            if (SuspendThread(thread.handle) != static_cast<DWORD>(-1))
            {
                thread.suspended = true;
            }
            else
            {
                DWORD exitCode = STILL_ACTIVE;
                if (!GetExitCodeThread(thread.handle, &exitCode) || exitCode == STILL_ACTIVE)
                {
                    ready = false;
                    break;
                }
            }
        }
    }
    bool changed = false;
    if (ready && std::memcmp(target, &expected, x86::WordSize) == 0)
    {
        std::memcpy(target, &replacement, x86::WordSize);
        FlushInstructionCache(GetCurrentProcess(), target, x86::WordSize);
        changed = true;
    }
    for (auto& thread : threads)
    {
        if (thread.suspended)
        {
            ResumeThread(thread.handle);
        }
    }
    for (const auto& thread : threads)
    {
        CloseHandle(thread.handle);
    }
    DWORD ignored = 0;
    if (writable && !VirtualProtect(target, x86::WordSize, old, &ignored))
    {
        NFSMODSDK::LogMessage(NFSMODSDK::LogLevel::Error, "Failed to restore pause publication page protection.");
    }
    return changed;
}

NFSMODSDK::UC08::NativePatch NFSMODSDK::UC08::NativePatch::Pointer(std::uintptr_t slot, std::uintptr_t target,
                                                     std::uintptr_t replacement)
{
    return {Rebase(slot), static_cast<std::uint32_t>(Rebase(target)), static_cast<std::uint32_t>(replacement),
            Kind::Pointer};
}

NFSMODSDK::UC08::NativePatch NFSMODSDK::UC08::NativePatch::Call(std::uintptr_t call, std::uintptr_t target,
                                                  std::uintptr_t replacement)
{
    const auto runtimeCall = Rebase(call);
    return {runtimeCall + x86::CallOperand, static_cast<std::uint32_t>(Rebase(target) - runtimeCall - x86::CallLength),
            static_cast<std::uint32_t>(replacement - runtimeCall - x86::CallLength), Kind::CallOperand};
}

NFSMODSDK::UC08::NativePatch NFSMODSDK::UC08::NativePatch::AddressOperand(std::uintptr_t operand, std::uintptr_t target,
                                                          std::uintptr_t replacement)
{
    return {Rebase(operand), static_cast<std::uint32_t>(Rebase(target)), static_cast<std::uint32_t>(replacement),
            Kind::AddressOperand};
}

NFSMODSDK::UC08::NativePatch NFSMODSDK::UC08::NativePatch::Jump(std::uintptr_t jump, std::uintptr_t target,
                                                 std::uintptr_t replacement)
{
    const auto runtimeJump = Rebase(jump);
    return {runtimeJump + x86::JumpOperand, static_cast<std::uint32_t>(Rebase(target) - runtimeJump - x86::JumpLength),
            static_cast<std::uint32_t>(replacement - runtimeJump - x86::JumpLength), Kind::JumpOperand};
}

bool NFSMODSDK::UC08::NativePatch::Matches() const
{
    const auto* memory = reinterpret_cast<const void*>(address);
    if (!IsReadable(memory, sizeof(before)) || ReadMemory<std::uint32_t>(memory) != before)
    {
        return false;
    }
    if (kind == Kind::CallOperand)
    {
        return ReadMemory<unsigned char>(reinterpret_cast<const void*>(address - x86::CallOperand)) == x86::CallOpcode;
    }
    if (kind == Kind::JumpOperand)
    {
        return ReadMemory<unsigned char>(reinterpret_cast<const void*>(address - x86::JumpOperand)) == x86::JumpOpcode;
    }
    return true;
}

bool NFSMODSDK::UC08::NativePatch::Apply(bool install) const
{
    const auto expected = install ? before : after;
    const auto replacement = install ? after : before;
    return kind == Kind::Pointer ? PatchWord(address, expected, replacement)
                                 : PatchPublishDisplacement(address, expected, replacement);
}
