#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::reinforcement
{
// AIPursuit primary, thiscall (recipe buffer, int* count), ret 8.
// Both callers subsequently account for the original pursuit's +E0 roster.
inline constexpr std::uintptr_t Compose = 0x00418290;
inline constexpr std::uintptr_t ComposeForSpawn = 0x00418625;
inline constexpr std::uintptr_t ComposeForRelease = 0x0044C73C;
inline constexpr std::array<unsigned char, 10> ComposePrefix = {0x83,0xEC,0x0C,0x55,0x56,0x57,0x8B,0x7C,0x24,0x20};

// Compose tests ISimable::GetPlayer for presence. A non-null result skips the 2/3-unit cap in EBX.
inline constexpr std::uintptr_t PlayerCheck = 0x004182C7;
inline constexpr std::uintptr_t PlayerCheckReturn = 0x004182CC;
inline constexpr std::array<unsigned char, 31> PlayerCheckBytes = {
    0x8B,0x42,0x20,0xFF,0xD0,0x85,0xC0,0x75,0x16,0x8B,0x0D,0xAC,0x6D,0xDE,0x00,
    0x8B,0x11,0x8B,0x42,0x2C,0xFF,0xD0,0xF6,0xD8,0x1B,0xC0,0x83,0xC0,0x03,0x8B,0xD8};
}
