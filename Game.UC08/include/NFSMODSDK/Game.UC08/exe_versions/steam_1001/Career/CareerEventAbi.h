#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::career_event
{
inline constexpr std::uintptr_t RefreshAvailable = 0x0062BC50;
inline constexpr std::size_t RefreshAvailableSlot = 0x48; // GCareerHub primary table.
inline constexpr std::uintptr_t ClearList = 0x007CC660;
inline constexpr std::uintptr_t AppendAvailable = 0x0062BC10;
inline constexpr std::size_t AvailableList = 0x20;
inline constexpr std::uintptr_t FindById = 0x00621770;
inline constexpr std::uintptr_t FindRaceByKey = 0x005FD720;
inline constexpr std::uintptr_t RaceNowVtable = 0x00BFDC64;
inline constexpr std::size_t RaceNowInterfaceOffset = 0x40;
inline constexpr std::uintptr_t NearbyEvent = 0x005FF040;
inline constexpr std::size_t NearbyEventSlot = 0x08;
inline constexpr std::uintptr_t EngageEvent = 0x00621F80;
inline constexpr std::size_t EngageEventSlot = 0x0C;
inline constexpr std::uintptr_t StartCurrent = 0x006338C0;
inline constexpr std::size_t CurrentCollectionKey = 0x38;
inline constexpr std::uintptr_t LuaStartKeyOperand = 0x00663575;
inline constexpr std::uintptr_t LuaStartCurrentOperand = 0x00663605;
inline constexpr std::uintptr_t RestartKeyCall = 0x0067AC5B;
inline constexpr std::uintptr_t IndexStartKeyCall = 0x00636090;
inline constexpr std::uintptr_t RestartCurrentCall = 0x0067AC66;

inline constexpr std::array<NFSMODSDK::UC08::vehicle::EntrySignature, 10> EntrySignatures = {{
    {LuaStartKeyOperand - 1, {0xBF, 0x20, 0x38, 0x63, 0x00}, 5},
    {LuaStartCurrentOperand - 1, {0xBF, 0xC0, 0x38, 0x63, 0x00}, 5},
    {RefreshAvailable, {0x81, 0xEC, 0x84, 0x00, 0x00, 0x00}, 6},
    {ClearList, {0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x37}, 6},
    {AppendAvailable, {0x56, 0x6A, 0x00, 0x8D, 0x71, 0x20}, 6},
    {FindById, {0x83, 0xEC, 0x08, 0x53, 0x8B, 0x5C, 0x24, 0x10}, 8},
    {FindRaceByKey, {0x53, 0x55, 0x56, 0x8B, 0xF1, 0x8B, 0x06}, 7},
    {NearbyEvent, {0x56, 0x8B, 0xF1, 0x8B, 0x06, 0x8B, 0x50, 0x1C}, 8},
    {EngageEvent, {0x6A, 0xFF, 0x68, 0x96, 0x3F, 0xBA, 0x00}, 7},
    {StartCurrent, {0x6A, 0xFF, 0x68, 0x82, 0x51, 0xBA, 0x00}, 7},
}};
}
