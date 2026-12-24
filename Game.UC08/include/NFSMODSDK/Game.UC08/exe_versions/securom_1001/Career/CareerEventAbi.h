#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::career_event
{
namespace address
{
inline constexpr std::uintptr_t RefreshAvailable = 0x0062B910;
inline constexpr std::uintptr_t RefreshAvailableSlot = 0x00BFFD54;
inline constexpr std::uintptr_t ClearList = 0x007CC6B0;
inline constexpr std::uintptr_t AppendAvailable = 0x0062B8D0;
inline constexpr std::uintptr_t FindById = 0x00621450;
inline constexpr std::uintptr_t FindRaceByKey = 0x005FD640;
inline constexpr std::uintptr_t NearbyEvent = 0x005FEF70;
inline constexpr std::uintptr_t NearbyEventSlot = 0x00BFEC8C;
inline constexpr std::uintptr_t EngageEvent = 0x00621C50;
inline constexpr std::uintptr_t EngageEventSlot = 0x00BFEC90;
inline constexpr std::uintptr_t StartCurrent = 0x00633610;
// Absolute function operands captured by the native Lua binding registration.
inline constexpr std::uintptr_t LuaStartKeyOperand = 0x006637A5;
inline constexpr std::uintptr_t LuaStartCurrentOperand = 0x00663835;
inline constexpr std::uintptr_t RestartKeyCall = 0x0067AC3B;
inline constexpr std::uintptr_t IndexStartKeyCall = 0x01DD03E3;
inline constexpr std::uintptr_t RestartCurrentCall = 0x0067AC46;
}
namespace layout
{
inline constexpr unsigned AvailableList = 0x20;
inline constexpr unsigned CurrentCollectionKey = 0x38;
}
inline constexpr std::array<vehicle::EntrySignature, 10> EntrySignatures = {{
    {address::LuaStartKeyOperand - 1, {0xBF, 0x50, 0x35, 0x63, 0x00}, 5},
    {address::LuaStartCurrentOperand - 1, {0xBF, 0x10, 0x36, 0x63, 0x00}, 5},
    {address::RefreshAvailable, {0x81, 0xEC, 0x84, 0x00, 0x00, 0x00}, 6},
    {address::ClearList, {0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x37}, 6},
    {address::AppendAvailable, {0x56, 0x6A, 0x00, 0x8D, 0x71, 0x20}, 6},
    {address::FindById, {0x83, 0xEC, 0x08, 0x53, 0x8B, 0x5C, 0x24, 0x10}, 8},
    {address::FindRaceByKey, {0x53, 0x55, 0x56, 0x8B, 0xF1, 0x8B, 0x06}, 7},
    {address::NearbyEvent, {0x56, 0x8B, 0xF1, 0x8B, 0x06, 0x8B, 0x50, 0x1C}, 8},
    {address::EngageEvent, {0x6A, 0xFF, 0x68, 0x16, 0x41, 0xBA, 0x00}, 7},
    {address::StartCurrent, {0x6A, 0xFF, 0x68, 0x02, 0x53, 0xBA, 0x00}, 7},
}};
}
