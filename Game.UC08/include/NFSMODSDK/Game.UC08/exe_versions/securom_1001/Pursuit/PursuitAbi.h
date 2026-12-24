#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::pursuit
{
namespace address
{
inline constexpr std::uintptr_t RefreshTarget = 0x00408940;
inline constexpr std::uintptr_t ResetTarget = 0x004088A0;
inline constexpr std::uintptr_t CopInterfaceKey = 0x00402A60;
inline constexpr std::uintptr_t EvaluateCandidate = 0x00428140;
inline constexpr std::uintptr_t StartPlayerPursuitSlot = 0x00BDCA18;
inline constexpr std::uintptr_t StartPlayerPursuit = 0x0043E2D0;
inline constexpr std::uintptr_t HumanSetPursuitSlot = 0x00BDE848;
inline constexpr std::uintptr_t SetVehiclePursuit = 0x00425850;
inline constexpr std::uintptr_t AttachPursuitSlot = 0x00BDF538;
inline constexpr std::uintptr_t AttachPursuit = 0x00447960;
inline constexpr std::uintptr_t BeginCopPursuitSlot = 0x00BDDCB4;
inline constexpr std::uintptr_t BeginCopPursuit = 0x0041A750;
inline constexpr std::uintptr_t InlineManagerRefresh = 0x0043E526;
} // namespace address
namespace layout
{
inline constexpr std::size_t TargetOwner = 0x0C;
inline constexpr std::size_t TargetSimable = 0x1C;
inline constexpr std::size_t TargetActive = 0x2C;
inline constexpr std::size_t AIToSimableField = 0x18;
inline constexpr std::size_t SetVehiclePursuit = 0xC4;
} // namespace layout
inline constexpr std::array<std::uintptr_t, 2> EvaluateCandidateCalls = {0x00433DC5, 0x00433E27};
inline constexpr std::array<std::uintptr_t, 3> RefreshCalls = {0x00416E23, 0x00416FD5, 0x00417069};
inline constexpr std::array<std::uintptr_t, 2> RefreshJumps = {0x00407252, 0x02EE0067};
inline constexpr std::array<vehicle::EntrySignature, 7> EntrySignatures = {{
    {address::RefreshTarget, {0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x2C, 0x00}, 7},
    {address::ResetTarget, {0x33, 0xC0, 0x88, 0x41, 0x2C, 0x88, 0x41, 0x40}, 8},
    {address::EvaluateCandidate, {0x6A, 0xFF, 0x68, 0xE8, 0x1E, 0xB9, 0x00}, 7},
    {address::StartPlayerPursuit, {0x83, 0xEC, 0x58, 0xF3, 0x0F, 0x2A}, 6},
    {address::SetVehiclePursuit, {0x56, 0x8B, 0xF1, 0x8B, 0x46, 0xE8}, 6},
    {address::AttachPursuit, {0x6A, 0xFF, 0x68, 0x5F, 0x35, 0xB9, 0x00}, 7},
    {address::BeginCopPursuit, {0x8B, 0x44, 0x24, 0x08, 0x56, 0x8B, 0xF1}, 7},
}};
} // namespace NFSMODSDK::UC08::pursuit
