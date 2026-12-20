#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::equipment
{
// ICopMgr +0x20, RET 0x20. The queue at primary +0x1F0 is relative to the
// manager owner, while the public cop interface starts at +0x40.
inline constexpr std::uintptr_t SpawnCop = 0x0043E1E0;
inline constexpr std::uintptr_t HelicopterAI = 0x00BDD40C;
inline constexpr std::uintptr_t Queue = 0x004372F0;
inline constexpr std::uintptr_t SetRoadblock = 0x00418790;
inline constexpr std::array<unsigned char, 7> StoreRoadblock{0x89, 0x86, 0xDC, 0, 0, 0, 0x74};
inline constexpr std::uintptr_t HashPreset = 0x00463A80;
inline constexpr std::array<unsigned char, 8> HashPrefix{0x8B, 0x4C, 0x24, 4, 0x85, 0xC9, 0x74, 0x25};
inline constexpr std::uintptr_t Create = 0x00899AB0;
inline constexpr std::uintptr_t Vtable = 0x00C342A8;
inline constexpr std::uintptr_t Destroy = 0x00899700;
inline constexpr std::uintptr_t Deploy = 0x00899910;
inline constexpr std::uintptr_t Ground = 0x0088FDC0;
inline constexpr std::array<unsigned char, 6> GroundPrefix{0xA1, 0x68, 0x9F, 0x33, 1, 0x83};
inline constexpr std::uintptr_t Orientation = 0x007B6400;
}
