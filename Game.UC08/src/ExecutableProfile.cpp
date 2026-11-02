#include <NFSMODSDK/Game.UC08/ExecutableProfile.h>
#include <NFSMODSDK/Core/Diagnostics.h>

#include <windows.h>
#include <wincrypt.h>
#include <psapi.h>

#include <array>
#include <cstring>
#include <limits>

namespace
{
bool HasReadAccess(DWORD protection)
{
    if (protection & (PAGE_GUARD | PAGE_NOACCESS))
    {
        return false;
    }
    switch (protection & 0xFF)
    {
    case PAGE_READONLY:
    case PAGE_READWRITE:
    case PAGE_WRITECOPY:
    case PAGE_EXECUTE_READ:
    case PAGE_EXECUTE_READWRITE:
    case PAGE_EXECUTE_WRITECOPY:
        return true;
    default:
        return false;
    }
}

bool TryReadPageAccess(std::uintptr_t first, std::uintptr_t last, bool& readable)
{
    using QueryPages = BOOL(WINAPI*)(HANDLE, PVOID, DWORD);
    // Only the API address and OS page size are stable. Page permissions and
    // game pointers are never cached. Older systems keep the VirtualQuery path.
    static const QueryPages query = []
    {
        const auto entry = GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "K32QueryWorkingSetEx");
        QueryPages function = nullptr;
        static_assert(sizeof(function) == sizeof(entry));
        std::memcpy(&function, &entry, sizeof(function));
        return function;
    }();
    static const DWORD pageSize = []
    {
        SYSTEM_INFO info{};
        GetSystemInfo(&info);
        return info.dwPageSize;
    }();
    if (!query || !pageSize)
    {
        return false;
    }
    // Hot reads are scalars and small object headers. Large range validation
    // retains the region walker rather than allocating a working-set array.
    std::array<PSAPI_WORKING_SET_EX_INFORMATION, 4> pages{};
    const auto firstPage = first / pageSize;
    const auto count = last / pageSize - firstPage + 1;
    if (count > pages.size())
    {
        return false;
    }
    for (std::size_t index = 0; index < count; ++index)
    {
        pages[index].VirtualAddress = reinterpret_cast<void*>((firstPage + index) * pageSize);
    }
    BOOL queried = FALSE;
    {
        NFSMODSDK::ScopedMemoryQuery timing(NFSMODSDK::MemoryQueryKind::Pages);
        queried = query(GetCurrentProcess(), pages.data(), static_cast<DWORD>(count * sizeof(pages[0])));
    }
    if (!queried)
    {
        return false;
    }
    for (std::size_t index = 0; index < count; ++index)
    {
        const auto attributes = pages[index].VirtualAttributes;
        if (!attributes.Valid)
        {
            return false; // Protection bits are undefined for nonresident pages.
        }
        if (!HasReadAccess(static_cast<DWORD>(attributes.Win32Protection)))
        {
            readable = false;
            return true;
        }
    }
    readable = true;
    return true;
}
} // namespace

std::uintptr_t NFSMODSDK::UC08::Rebase(std::uintptr_t address)
{
    // The main executable remains mapped at the same base for this process.
    // Avoid querying the loader for every native call and field access.
    static const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    return base + address - PreferredBase;
}

bool NFSMODSDK::UC08::IsReadable(const void* address, std::size_t size)
{
    auto cursor = reinterpret_cast<std::uintptr_t>(address);
    if (!cursor || size > std::numeric_limits<std::uintptr_t>::max() - cursor)
    {
        return false;
    }
    const auto end = cursor + size;
    bool readable = false;
    if (size && TryReadPageAccess(cursor, end - 1, readable))
    {
        return readable;
    }
    while (cursor < end)
    {
        MEMORY_BASIC_INFORMATION info{};
        SIZE_T queried = 0;
        {
            NFSMODSDK::ScopedMemoryQuery timing(NFSMODSDK::MemoryQueryKind::Region);
            queried = VirtualQuery(reinterpret_cast<void*>(cursor), &info, sizeof(info));
        }
        if (!queried || info.State != MEM_COMMIT || !HasReadAccess(info.Protect))
        {
            return false;
        }
        const auto next = reinterpret_cast<std::uintptr_t>(info.BaseAddress) + info.RegionSize;
        if (next <= cursor)
        {
            return false;
        }
        cursor = next;
    }
    return true;
}

bool NFSMODSDK::UC08::VerifyFileSha256(const wchar_t* path, const std::array<unsigned char, 32>& expected)
{
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
    {
        return false;
    }

    HCRYPTPROV provider = 0;
    HCRYPTHASH hash = 0;
    bool ok = CryptAcquireContextW(&provider, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT) != FALSE;
    if (ok)
    {
        ok = CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash) != FALSE;
    }
    std::array<BYTE, 65536> block{};
    while (ok)
    {
        DWORD count = 0;
        if (!ReadFile(file, block.data(), static_cast<DWORD>(block.size()), &count, nullptr))
        {
            ok = false;
            break;
        }
        if (!count)
        {
            break;
        }
        ok = CryptHashData(hash, block.data(), count, 0) != FALSE;
    }
    BYTE actual[32]{};
    DWORD size = sizeof(actual);
    if (ok)
    {
        ok = CryptGetHashParam(hash, HP_HASHVAL, actual, &size, 0) != FALSE && size == sizeof(actual);
    }
    if (hash)
    {
        CryptDestroyHash(hash);
    }
    if (provider)
    {
        CryptReleaseContext(provider, 0);
    }
    CloseHandle(file);
    return ok && !std::memcmp(expected.data(), actual, sizeof(actual));
}

bool NFSMODSDK::UC08::VerifyExecutable()
{
    // Whole-file identity and exact image size are not compatibility gates:
    // each integration verifies the instructions/vtables it actually uses.
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
    if (!IsReadable(dos, sizeof(*dos)) || dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < 0)
    {
        return false;
    }
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(reinterpret_cast<const BYTE*>(dos) + dos->e_lfanew);
    return IsReadable(nt, sizeof(*nt)) && nt->Signature == IMAGE_NT_SIGNATURE &&
           nt->FileHeader.Machine == IMAGE_FILE_MACHINE_I386 &&
           nt->FileHeader.SizeOfOptionalHeader >= sizeof(IMAGE_OPTIONAL_HEADER32) &&
           nt->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC;
}
