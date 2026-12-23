#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::traffic
{
// The service passes its vehicle vector at +78. Cleanup reads items at +4
// and count at +C, then unregisters at most one car through the manager.
struct VehicleList
{
    void* table;
    void** items;
    unsigned capacity;
    unsigned count;
};
// Both callers pass the traffic manager in ECX, then calculate its budget.
inline constexpr std::array<std::uintptr_t, 2> DensityCalls{0x0043D6C5, 0x0044B7B8};
inline constexpr std::uintptr_t CalculateDensity = 0x004109A0;
inline constexpr std::array<unsigned char, 19> DensityPrefix{
    0xF3,0x0F,0x10,0x05,0xB0,0x97,0xBD,0x00,0x56,0x8B,0xF1,0xF3,0x0F,0x11,0x86,0x84,0x01,0x00,0x00};
inline constexpr unsigned Density = 0x184;
inline constexpr std::uintptr_t CleanupCall = 0x0044B79B;
inline constexpr std::uintptr_t Cleanup = 0x0042B400;
inline constexpr std::array<unsigned char, 10> CleanupPrefix = {0x83,0xEC,0x10,0x83,0x3D,0xDC,0x93,0xDE,0x00,0x00};
}
