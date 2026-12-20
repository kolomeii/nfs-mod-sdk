#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::runtime
{
// AIEncounterManager secondary service table (RTTI this-adjustment +4).
// Runtime memory on steam_1001: slot points to the exact 455560h service.
inline constexpr std::uintptr_t EncounterServiceSlot = 0x00BDE494;

// Steam witnesses: 42F7E0, 42F810, and 43E272 (list/count and virtual getter).
inline constexpr std::uintptr_t LocalPlayers = 0x00DE99DC;
inline constexpr std::uintptr_t LocalPlayerCount = 0x00DE99E4;
inline constexpr std::array<std::uintptr_t, 3> LocalPlayerVtables = {
    0x00C24A1C, 0x00C24C0C, 0x00C24E2C};
inline constexpr std::size_t PlayerGetSimableSlot = 0x04;
inline constexpr std::size_t PlayerGetPortSlot = 0x38;
// 42F956: fetch ISimable owner, push IVehicle key, call QueryInterface.
inline constexpr std::size_t SimableInterfaceOwner = 0x04;
// Native light-mask setters use these independent cop-light bits.
inline constexpr unsigned EmergencyLightMask = 0x0000F000;
}
