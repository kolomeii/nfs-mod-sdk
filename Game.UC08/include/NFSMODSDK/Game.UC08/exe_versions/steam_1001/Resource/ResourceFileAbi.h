#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::resource_file
{
// Stock boot BUN request uses the same allocator token with ResourceGroup::Global.
inline constexpr std::uintptr_t GlobalResourceAllocator = 0x00D3BDD4;
inline constexpr std::uintptr_t GlobalAllocatorRead = 0x005F7678;
inline constexpr std::uintptr_t BootGlobalRequestCall = 0x005F7691;
inline constexpr std::uintptr_t Request = 0x006AE5F0;
inline constexpr std::uintptr_t IsComplete = 0x0054A8C0;
inline constexpr std::array<unsigned char, 8> RequestPrefix = {0x8B, 0x44, 0x24, 0x20, 0x8B, 0x4C, 0x24, 0x1C};
inline constexpr std::array<unsigned char, 10> IsCompletePrefix = {0x83, 0x79, 0x38, 0x00, 0x74, 0x0C, 0x83, 0x79, 0x34, 0x00};
}
