#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::world_map
{
inline constexpr std::uintptr_t DistrictScreenVtable = 0x00BF3A1C;
inline constexpr std::uintptr_t WorldScreenVtable = 0x00BF3B84;
inline constexpr std::size_t CreateEventIconsSlot = 0xBC;
inline constexpr std::uintptr_t CreateEventIcons = 0x005B8A50;
inline constexpr std::uintptr_t FindEventCall = 0x005B8BAD;
inline constexpr std::uintptr_t EventCompleted = 0x0057BCB0;
inline constexpr std::uintptr_t EventCompletedCall = 0x005B8C7D;
inline constexpr std::uintptr_t EventFlags = 0x0057BC70;
inline constexpr std::uintptr_t EventFlagsCall = 0x005B8C8B;
inline constexpr std::uintptr_t MissionDescription = 0x005949D0;
inline constexpr std::uintptr_t MissionDescriptionCall = 0x005BD404;
inline constexpr std::uintptr_t BuildEventIcon = 0x005A3050;
inline constexpr std::uintptr_t BuildEventIconCall = 0x005B8F26;
inline constexpr std::uintptr_t BuildSelectedEventIconCall = 0x005BDC69;
inline constexpr std::uintptr_t CreateEventSymbolCall = 0x005A335A;
inline constexpr std::uintptr_t InvokeScreen = 0x0055ADE0;
inline constexpr std::uintptr_t PackageFactoryVtable = 0x00C2FF8C;
inline constexpr std::size_t FactoryLoadSlot = 0x0C;
inline constexpr std::uintptr_t LoadAptPackage = 0x0083B8E0;
inline constexpr std::array<NFSMODSDK::UC08::vehicle::EntrySignature, 7> EventSignatures = {{
    {BuildEventIcon, {0x81, 0xEC, 0x44, 0x01, 0x00, 0x00}, 6},
    {InvokeScreen, {0x81, 0xEC, 0x08, 0x02, 0x00, 0x00}, 6},
    {LoadAptPackage, {0x6A, 0xFF, 0x68, 0x32, 0x72, 0xBB, 0x00}, 7},
    {CreateEventIcons, {0x6A, 0xFF, 0x68, 0x48, 0xF4, 0xB9, 0x00}, 7},
    {EventCompleted, {0x51, 0x56, 0x8B, 0xF1, 0x8D, 0x44, 0x24, 0x0C}, 8},
    {EventFlags, {0x51, 0x56, 0x8B, 0xF1, 0x8D, 0x44, 0x24, 0x0C}, 8},
    {MissionDescription, {0x56, 0x8B, 0x74, 0x24, 0x08, 0x56}, 6},
}};
}
