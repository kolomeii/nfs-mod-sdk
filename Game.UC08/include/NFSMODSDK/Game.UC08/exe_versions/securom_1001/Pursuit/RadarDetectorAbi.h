#pragma once

#include <NFSMODSDK/Game.UC08/ExecutableProfile.h>
#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::radar_detector
{
namespace address
{
inline constexpr std::uintptr_t Update = 0x005CAED0;
inline constexpr std::uintptr_t ReadFloat = NFSMODSDK::UC08::address::GetDALFloat;
inline constexpr std::uintptr_t ReadIntervalCall = 0x005CAF84;
inline constexpr std::uintptr_t ReadCooldownCall = 0x005CAF53;
inline constexpr std::uintptr_t DetectionRange = 0x00D2D2D8;
inline constexpr std::uintptr_t Vtable = 0x00BFA2D0;
} // namespace address
inline constexpr unsigned IntervalField = 0x232F;
inline constexpr unsigned CooldownField = 0x232C;
inline constexpr std::array<vehicle::EntrySignature, 4> EntrySignatures = {{
    {address::Update, {0x83, 0xEC, 0x24, 0x56, 0x57, 0x6A, 0xFF}, 7},
    {address::ReadFloat, {0x80, 0x79, 0x49, 0x00, 0x74, 0x15}, 6},
    {address::ReadIntervalCall, {0xE8, 0x87, 0xE6, 0xF4, 0xFF}, 5},
    {address::ReadCooldownCall, {0xE8, 0xB8, 0xE6, 0xF4, 0xFF}, 5},
}};
} // namespace NFSMODSDK::UC08::radar_detector
