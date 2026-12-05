#pragma once

#include <NFSMODSDK/Game.UC08/ExecutableProfile.h>
#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::heat
{
// Native perpetrator default attribute 69A0AE94 in class 0DE179B5.
inline constexpr float MaximumHeat = 5.0f;
inline constexpr unsigned ConfigurationClass = 0x0DE179B5;
inline constexpr unsigned DefaultConfiguration = 0xEEC2271A;
inline constexpr unsigned InfractionCostPerLevel = 0xAAF5E49F;
namespace address
{
inline constexpr std::uintptr_t HeatRoundingEpsilon = 0x00BE2D38;
inline constexpr std::uintptr_t ConstructConfiguration = NFSMODSDK::UC08::address::ConstructAttribInstance;
inline constexpr std::uintptr_t FindConfiguration = NFSMODSDK::UC08::address::FindAttribCollection;
inline constexpr std::uintptr_t PerpetratorKey = 0x004022E0;
inline constexpr std::uintptr_t GetHeat = 0x0040CFE0;
inline constexpr std::uintptr_t SetHeat = 0x00432F30;
inline constexpr std::uintptr_t HumanUpdate = 0x0043C540;
inline constexpr std::uintptr_t HumanUpdateSlot = 0x00BDE97C;
inline constexpr std::uintptr_t HumanSetHeatSlot = 0x00BDE6BC;
inline constexpr std::uintptr_t RacerSetHeatSlot = 0x00BDD2C4;
inline constexpr std::uintptr_t HumanPerpetrator = 0x00BDE6B4;
inline constexpr std::uintptr_t RacerPerpetrator = 0x00BDD2BC;
inline constexpr std::uintptr_t RacecarPerpetrator = 0x00BDD60C;
inline constexpr std::uintptr_t Perpetrator = 0x00BDCF8C;
inline constexpr std::uintptr_t SetPursuitHeat = 0x00418250;
inline constexpr std::uintptr_t PursuitHeatEscalationCall = 0x00453639;
// Pursuit escalation (0x00418878..0x004188F7): when pending ([+0x138]) outside a race, the heat
// jumps to maximum heat (+0xF8) plus an integer of the current pursuitlevels row (+0x110).
inline constexpr std::uintptr_t PursuitEscalationJumpCall = 0x004188F7;
inline constexpr std::uintptr_t HeatUpNotificationCall = 0x00433071;
inline constexpr std::uintptr_t HeatUpNotification = 0x0040CEC0;
} // namespace address
namespace layout
{
inline constexpr std::size_t PerpetratorInterface = 0x1388;
inline constexpr std::size_t Heat = 0x14;
inline constexpr std::size_t PursuitHeat = 0xF4;
inline constexpr std::size_t PursuitBaseHeat = 0xF0;
inline constexpr std::size_t PursuitMaximumHeat = 0xF8;
} // namespace layout
inline constexpr std::array<vehicle::EntrySignature, 9> EntrySignatures = {{
    {address::PursuitHeatEscalationCall, {0xE8, 0x12, 0x4C, 0xFC, 0xFF}, 5},
    {address::PursuitEscalationJumpCall, {0xE8, 0x54, 0xF9, 0xFF, 0xFF}, 5},
    {address::ConstructConfiguration, {0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04, 0x33, 0xD2}, 8},
    {address::FindConfiguration, {0xE9, 0x3C, 0x11, 0xFF, 0xFF}, 5},
    {address::GetHeat, {0xD9, 0x41, 0x14, 0xC3}, 4},
    {address::SetHeat, {0x6A, 0xFF, 0x68, 0x68, 0x6A, 0xBB, 0x00}, 7},
    {address::HumanUpdate, {0x51, 0x53, 0x56, 0x57, 0x8B, 0xF9}, 6},
    {address::SetPursuitHeat, {0xF3, 0x0F, 0x10, 0x4C, 0x24, 0x04, 0x56, 0x8B, 0xF1}, 9},
    {address::HeatUpNotification, {0xFF, 0x25, 0x9C, 0xC7, 0xD9, 0x01}, 6},
}};
} // namespace NFSMODSDK::UC08::heat
