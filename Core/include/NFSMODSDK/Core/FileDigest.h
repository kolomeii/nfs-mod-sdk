#pragma once

#include <array>

namespace NFSMODSDK
{
using Sha256Digest = std::array<unsigned char, 32>;
// Returns false for a missing or unreadable file and leaves the output unchanged.
bool ReadFileSha256(const wchar_t* path, Sha256Digest& digest);
bool VerifyFileSha256(const wchar_t* path, const Sha256Digest& expected);
}
