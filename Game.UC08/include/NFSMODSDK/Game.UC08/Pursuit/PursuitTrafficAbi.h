#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::pursuit_traffic
{
namespace address
{
inline constexpr std::uintptr_t CalculateDensity = 0x00410A20;
inline constexpr std::uintptr_t AmbientDensityCall = 0x0044B868;
inline constexpr std::uintptr_t ExplicitDensityCall = 0x0043D735;
inline constexpr std::uintptr_t CalculateBudget = 0x0042B020;
inline constexpr std::uintptr_t Manager = 0x00DFAB38;
} // namespace address
namespace layout
{
inline constexpr std::size_t ManagerInterface = 0x40;
inline constexpr std::size_t Density = 0x184;
} // namespace layout
inline constexpr std::array<vehicle::EntrySignature, 2> EntrySignatures = {{
    {address::CalculateDensity, {0xF3, 0x0F, 0x10, 0x05, 0xB0, 0xA7, 0xBD, 0x00, 0x56, 0x8B, 0xF1}, 11},
    {address::CalculateBudget, {0x51, 0x56, 0x8B, 0xF1, 0xEB, 0x0E}, 6},
}};
} // namespace NFSMODSDK::UC08::pursuit_traffic
