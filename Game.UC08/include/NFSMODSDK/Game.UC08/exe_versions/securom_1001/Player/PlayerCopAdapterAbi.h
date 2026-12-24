#pragma once

#include <NFSMODSDK/Game.UC08/Pursuit/PolicePursuitAbi.h>

namespace NFSMODSDK::UC08::player_cop_adapter
{
namespace address
{
inline constexpr std::uintptr_t BuildFormationSlots = 0x0044F670;
inline constexpr std::uintptr_t BuildFormationSlotsCall = 0x00452DCF;
inline constexpr std::uintptr_t FormationArrivalDistance = 0x00BDA0D0;
} // namespace address
namespace layout
{
inline constexpr std::size_t PursuitCops = 0x48;
inline constexpr std::size_t TargetPosition = 0x10;
inline constexpr std::size_t BodyVelocity = 0x24;
inline constexpr std::size_t BodyForward = 0x34;
inline constexpr std::size_t BodyWorldToLocal = 0xB4;
inline constexpr std::size_t FormationSlotSize = 0x1C;
inline constexpr std::size_t VectorBegin = 0;
inline constexpr std::size_t VectorEnd = 4;
inline constexpr std::size_t VectorCapacity = 8;
} // namespace layout
inline constexpr std::array<vehicle::EntrySignature, 2> EntrySignatures = {{
    {address::BuildFormationSlots, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, 6},
    {address::BuildFormationSlotsCall, {0xE8, 0x9C, 0xC8, 0xFF, 0xFF}, 5},
}};
} // namespace NFSMODSDK::UC08::player_cop_adapter
