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

namespace NFSMODSDK::UC08
{
namespace
{
std::uintptr_t BeginAddress(const NativePatch& patch)
{
    if (patch.kind == NativePatch::Kind::CallOperand) return patch.address - x86::CallOperand;
    if (patch.kind == NativePatch::Kind::JumpOperand) return patch.address - x86::JumpOperand;
    return patch.address;
}

bool MatchesBytes(const NativePatch& patch)
{
    const auto* operand = reinterpret_cast<const void*>(patch.address);
    if (std::memcmp(operand, &patch.before, x86::WordSize)) return false;
    const auto* opcode = reinterpret_cast<const unsigned char*>(BeginAddress(patch));
    if (patch.kind == NativePatch::Kind::CallOperand) return *opcode == x86::CallOpcode;
    if (patch.kind == NativePatch::Kind::JumpOperand) return *opcode == x86::JumpOpcode;
    return true;
}

bool WriteOperand(const NativePatch& patch, bool install)
{
    const std::uint32_t expected = install ? patch.before : patch.after;
    const std::uint32_t value = install ? patch.after : patch.before;
    if (patch.kind == NativePatch::Kind::Pointer)
    {
        auto* slot = reinterpret_cast<volatile LONG*>(patch.address);
        const LONG previous = InterlockedCompareExchange(slot, static_cast<LONG>(value), static_cast<LONG>(expected));
        return static_cast<std::uint32_t>(previous) == expected;
    }
    void* target = reinterpret_cast<void*>(patch.address);
    if (std::memcmp(target, &expected, x86::WordSize)) return false;
    std::memcpy(target, &value, x86::WordSize);
    return true;
}

class GameThreads final
{
public:
    ~GameThreads()
    {
        for (HANDLE thread : m_threads)
            if (thread) CloseHandle(thread);
    }

    bool Collect()
    {
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (snapshot == INVALID_HANDLE_VALUE)
        {
            LogMessage(LogLevel::Error, "Hook thread snapshot failed: error=%lu.", GetLastError());
            return false;
        }
        THREADENTRY32 entry{};
        entry.dwSize = sizeof(entry);
        BOOL found = Thread32First(snapshot, &entry);
        while (found)
        {
            if (entry.th32OwnerProcessID == GetCurrentProcessId() && entry.th32ThreadID != GetCurrentThreadId())
            {
                HANDLE thread = OpenThread(THREAD_SUSPEND_RESUME | THREAD_QUERY_INFORMATION, FALSE, entry.th32ThreadID);
                if (thread)
                {
                    const DWORD owner = GetProcessIdOfThread(thread);
                    if (owner == GetCurrentProcessId()) m_threads.push_back(thread);
                    else
                    {
                        const DWORD error = GetLastError();
                        CloseHandle(thread);
                        if (!owner)
                        {
                            CloseHandle(snapshot);
                            LogMessage(LogLevel::Error, "Hook thread owner unavailable: error=%lu.", error);
                            return false;
                        }
                    }
                }
                else if (GetLastError() != ERROR_INVALID_PARAMETER)
                {
                    LogMessage(LogLevel::Error, "Hook thread open failed: id=%lu error=%lu.", entry.th32ThreadID,
                               GetLastError());
                    CloseHandle(snapshot);
                    return false;
                }
            }
            found = Thread32Next(snapshot, &entry);
        }
        const DWORD error = GetLastError();
        CloseHandle(snapshot);
        if (error == ERROR_NO_MORE_FILES) return true;
        LogMessage(LogLevel::Error, "Hook thread enumeration failed: error=%lu.", error);
        return false;
    }

    // No heap allocation, memory observers or log calls until all threads have resumed.
    bool Pause()
    {
        for (HANDLE& thread : m_threads)
        {
            if (SuspendThread(thread) == static_cast<DWORD>(-1))
            {
                const DWORD error = GetLastError();
                DWORD exitCode = STILL_ACTIVE;
                if (!GetExitCodeThread(thread, &exitCode) || exitCode == STILL_ACTIVE)
                {
                    Resume();
                    LogMessage(LogLevel::Error, "Hook thread suspension failed: error=%lu.", error);
                    return false;
                }
                CloseHandle(thread);
                thread = nullptr;
            }
            ++m_paused;
        }
        return true;
    }

    void Resume()
    {
        while (m_paused)
        {
            HANDLE thread = m_threads[--m_paused];
            if (thread) ResumeThread(thread);
        }
    }

private:
    std::vector<HANDLE> m_threads;
    std::size_t m_paused = 0;
};

class WritablePages final
{
public:
    ~WritablePages()
    {
        for (const Page& page : m_pages)
        {
            DWORD ignored = 0;
            if (!VirtualProtect(page.start, 1, page.protection, &ignored))
                LogMessage(LogLevel::Error, "Cannot restore hook page %p: error=%lu.", page.start, GetLastError());
        }
    }

    bool Prepare(const NativePatch* patches, std::size_t count)
    {
        SYSTEM_INFO info{};
        GetSystemInfo(&info);
        const std::uintptr_t mask = ~(info.dwPageSize - 1);
        for (std::size_t i = 0; i < count; ++i)
        {
            const std::uintptr_t address = patches[i].address;
            if (!MakeWritable(address & mask) || !MakeWritable((address + x86::WordSize - 1) & mask)) return false;
        }
        return true;
    }

private:
    struct Page
    {
        void* start;
        DWORD protection;
    };

    bool MakeWritable(std::uintptr_t address)
    {
        void* start = reinterpret_cast<void*>(address);
        for (const Page& page : m_pages)
            if (page.start == start) return true;
        DWORD old = 0;
        if (!VirtualProtect(start, 1, PAGE_EXECUTE_READWRITE, &old))
        {
            LogMessage(LogLevel::Error, "Cannot prepare hook page %p: error=%lu.", start, GetLastError());
            return false;
        }
        m_pages.push_back({start, old});
        return true;
    }

    std::vector<Page> m_pages;
};
} // namespace

bool NativePatch::Publish(const NativePatch* patches, std::size_t count)
{
    if (!count) return true;
    if (!patches) return false;
    for (std::size_t i = 0; i < count; ++i)
    {
        const NativePatch& patch = patches[i];
        if ((patch.kind == Kind::Pointer && patch.address % x86::WordSize) || !patch.Matches())
        {
            LogMessage(LogLevel::Error, "Hook preflight failed: index=%u address=%08X kind=%u.",
                       unsigned(i), unsigned(patch.address), unsigned(patch.kind));
            return false;
        }
        for (std::size_t j = 0; j < i; ++j)
        {
            if (BeginAddress(patch) < patches[j].address + x86::WordSize &&
                BeginAddress(patches[j]) < patch.address + x86::WordSize)
            {
                LogMessage(LogLevel::Error, "Overlapping hooks at %08X and %08X.",
                           unsigned(patches[j].address), unsigned(patch.address));
                return false;
            }
        }
    }

    GameThreads threads;
    if (!threads.Collect()) return false;
    WritablePages pages;
    if (!pages.Prepare(patches, count) || !threads.Pause()) return false;

    std::size_t verified = 0;
    while (verified < count && MatchesBytes(patches[verified])) ++verified;
    std::size_t written = 0;
    if (verified == count)
        while (written < count && WriteOperand(patches[written], true)) ++written;
    const bool success = written == count && FlushInstructionCache(GetCurrentProcess(), nullptr, 0);
    const DWORD flushError = written == count && !success ? GetLastError() : ERROR_SUCCESS;
    const std::size_t conflict = verified < count ? verified : written;
    std::size_t failedRestore = count;
    if (!success && written)
    {
        while (written)
        {
            --written;
            if (!WriteOperand(patches[written], false)) failedRestore = written;
        }
        FlushInstructionCache(GetCurrentProcess(), nullptr, 0);
    }
    threads.Resume();
    if (conflict < count)
        LogMessage(LogLevel::Error, "Hook changed during publication: index=%u address=%08X.",
                   unsigned(conflict), unsigned(patches[conflict].address));
    if (flushError)
        LogMessage(LogLevel::Error, "Hook cache flush failed: error=%lu.", flushError);
    if (failedRestore < count)
        LogMessage(LogLevel::Error, "Hook rollback failed at %08X.", unsigned(patches[failedRestore].address));
    return success;
}
} // namespace NFSMODSDK::UC08

bool NFSMODSDK::UC08::PatchPublishDisplacement(std::uintptr_t address, std::uint32_t expected, std::uint32_t replacement)
{
    const NativePatch patch{address, expected, replacement, NativePatch::Kind::AddressOperand};
    return NativePatch::Publish(&patch, 1);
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
    const std::uintptr_t start = BeginAddress(*this);
    return IsReadable(reinterpret_cast<const void*>(start), address - start + x86::WordSize) && MatchesBytes(*this);
}

bool NFSMODSDK::UC08::NativePatch::Apply(bool install) const
{
    const auto expected = install ? before : after;
    const auto replacement = install ? after : before;
    return kind == Kind::Pointer ? PatchWord(address, expected, replacement)
                                 : PatchPublishDisplacement(address, expected, replacement);
}
