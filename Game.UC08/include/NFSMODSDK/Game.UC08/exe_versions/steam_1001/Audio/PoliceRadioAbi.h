#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::police_radio
{
// AddCop: EBX retains the IVehicle argument; EAX holds its collection key.
inline constexpr std::uintptr_t AddCop = 0x007DCCF0;
inline constexpr std::uintptr_t FederalVehicleCompare = 0x007DCD74;
inline constexpr std::uintptr_t AddCopVehicleArgument = 0x007DCD19;
inline constexpr std::array<unsigned char, 5> AddCopVehicleArgumentBytes = {0x8B, 0x5C, 0x24, 0x5C, 0x8B};
inline constexpr std::array<unsigned char, 20> FederalCollectionRead = {
    0x8B, 0x13, 0x8B, 0xF0, 0x8B, 0x42, 0x6C, 0x8B, 0xCB, 0x89,
    0x74, 0x24, 0x30, 0xC6, 0x44, 0x24, 0x17, 0x00, 0xFF, 0xD0};
inline constexpr std::size_t VehicleKeySlot = 0x74;
}
