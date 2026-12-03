#include <NFSMODSDK/Core/FileDigest.h>

#include <windows.h>
#include <wincrypt.h>

bool NFSMODSDK::ReadFileSha256(const wchar_t* path, Sha256Digest& digest)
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
    Sha256Digest actual{};
    DWORD size = static_cast<DWORD>(actual.size());
    if (ok)
    {
        ok = CryptGetHashParam(hash, HP_HASHVAL, actual.data(), &size, 0) != FALSE && size == actual.size();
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
    if (ok)
        digest = actual;
    return ok;
}

bool NFSMODSDK::VerifyFileSha256(const wchar_t* path, const Sha256Digest& expected)
{
    Sha256Digest actual{};
    return ReadFileSha256(path, actual) && actual == expected;
}
