#pragma once

#include <NFSMODSDK/Core/FileDigest.h>

#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001
{
// Official Steam executable observed on disk. Identity does not imply ABI support.
inline constexpr std::uintptr_t PreferredBase = 0x00400000;
inline constexpr std::uint32_t EntryRva = 0x010082ED;
inline constexpr std::uint32_t ImageSize = 0x0105C000;
inline constexpr std::uint32_t FileSize = 10933520;
inline constexpr Sha256Digest ExecutableSha256 = {
    0x8E, 0x52, 0x73, 0x35, 0x22, 0x8C, 0x00, 0xBC, 0x8B, 0x61, 0x1A, 0xC3, 0x39, 0xB3, 0x17, 0xCE,
    0x21, 0x02, 0x98, 0x48, 0xA0, 0xF7, 0xCE, 0x02, 0x8B, 0xB3, 0x0A, 0xD0, 0x6D, 0xBE, 0xE0, 0x1D};
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001
