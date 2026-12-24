#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::racer_pacing
{
namespace address
{
inline constexpr std::uintptr_t UpdateGlueCall = 0x0043BF49;
inline constexpr std::uintptr_t UpdateGlue = 0x004356C0;
inline constexpr std::uintptr_t RacerAI = 0x00BDD38C;
inline constexpr std::uintptr_t RacecarAI = 0x00BDD6DC;
inline constexpr std::uintptr_t GetGlueSkill = 0x00442B60;
inline constexpr std::uintptr_t InitializeBaseSkill = 0x0041C030;
} // namespace address
namespace layout
{
// IVehicleAI is primary+44. The three ratings precede the native glue object.
inline constexpr std::size_t AIRatings = 0x138C;
inline constexpr std::size_t AIGlue = 0x1398;
inline constexpr std::size_t GlueIntensity = 0x1C;
inline constexpr std::size_t GlueSkillAdjustment = 0x20;
inline constexpr std::size_t RatingsSize = 3 * sizeof(float);
} // namespace layout
inline constexpr std::array<vehicle::EntrySignature, 3> EntrySignatures = {{
    {address::UpdateGlue, {0x0F, 0x57, 0xC0, 0x8B, 0x44, 0x24, 0x0C, 0x83, 0xEC, 0x24}, 10},
    {address::GetGlueSkill, {0x51, 0xF3, 0x0F, 0x10, 0x81, 0xB4, 0x13, 0x00, 0x00}, 9},
    {address::InitializeBaseSkill, {0x0F, 0x57, 0xC0, 0x83, 0xEC, 0x08, 0x53, 0x55, 0x56}, 9},
}};
} // namespace NFSMODSDK::UC08::racer_pacing
