#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::world_map
{
inline constexpr std::uintptr_t DistrictScreenVtable = 0x00BF3A1C;
inline constexpr std::uintptr_t WorldScreenVtable = 0x00BF3B84;
inline constexpr std::size_t CreateEventIconsSlot = 0xBC;
inline constexpr std::uintptr_t CreateEventIcons = 0x005B8A50;
inline constexpr std::uintptr_t CreateFreeroamIcons = 0x0057B230;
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
// CreateFreeroamIcons (57B230) uses the same movie binding, allocator and
// projection as CreatePlayerIcon. The latter constructs a plain AptMapItem.
inline constexpr std::uintptr_t ConstructItem = 0x0056D4E0;
inline constexpr std::uintptr_t ConstructShop = 0x0056D5C0;
inline constexpr std::uintptr_t ShopVtable = 0x00BEDD24;
inline constexpr std::uintptr_t ShowShopCall = 0x005BD82F;
inline constexpr std::uintptr_t ShowShop = 0x00594470;
inline constexpr std::uintptr_t SetScreenText = 0x0057BBB0;
inline constexpr std::uintptr_t SelectShopCall = 0x005A249E;
inline constexpr std::uintptr_t LeaveMap = 0x00593980;
inline constexpr unsigned OpenCarsResult = 0x06;
inline constexpr std::uintptr_t ActiveDistrict = 0x00D9902C;
inline constexpr unsigned SelectedItem = 0xE0;
inline constexpr unsigned ShopSize = 0xCC;
inline constexpr unsigned ShopSerial = 0xB4;
inline constexpr unsigned ItemKind = 0xB8;
inline constexpr unsigned ShopId = 0xC8;
inline constexpr std::uintptr_t ConstructBinding = 0x0055B050;
inline constexpr std::uintptr_t Allocate = 0x005F6340;
inline constexpr std::uintptr_t Allocator = 0x00DA5320;
inline constexpr std::uintptr_t ProjectDistrict = 0x0054C9D0;
inline constexpr std::uintptr_t ProjectWorld = 0x0054CDB0;
inline constexpr std::uintptr_t GetIconSize = 0x0054C630;
inline constexpr std::uintptr_t PackageFactoryVtable = 0x00C2FF8C;
inline constexpr std::size_t FactoryLoadSlot = 0x0C;
inline constexpr std::uintptr_t LoadAptPackage = 0x0083B8E0;
inline constexpr std::array<NFSMODSDK::UC08::vehicle::EntrySignature, 15> EventSignatures = {{
    {ConstructShop, {0x8B, 0x44, 0x24, 0x24, 0xD9, 0x44, 0x24, 0x18}, 8},
    {ShowShop, {0x81, 0xEC, 0x9C, 0x00, 0x00, 0x00, 0xA1, 0x88}, 8},
    {LeaveMap, {0x56, 0x8B, 0xF1, 0xC6, 0x86, 0x01, 0x01, 0x00}, 8},
    {SetScreenText, {0xB8, 0x04, 0x1C, 0x00, 0x00, 0xE8, 0x76, 0x28}, 8},
    {CreateFreeroamIcons, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x6A, 0xFF}, 8},
    {ConstructItem, {0x8B, 0x44, 0x24, 0x0C, 0xF3, 0x0F, 0x10, 0x44}, 8},
    {ConstructBinding, {0x8B, 0x44, 0x24, 0x04, 0x53, 0x56, 0x57, 0x8B}, 8},
    {Allocate, {0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C, 0x81, 0xFD}, 8},
    {BuildEventIcon, {0x81, 0xEC, 0x44, 0x01, 0x00, 0x00}, 6},
    {InvokeScreen, {0x81, 0xEC, 0x08, 0x02, 0x00, 0x00}, 6},
    {LoadAptPackage, {0x6A, 0xFF, 0x68, 0x32, 0x72, 0xBB, 0x00}, 7},
    {CreateEventIcons, {0x6A, 0xFF, 0x68, 0x48, 0xF4, 0xB9, 0x00}, 7},
    {EventCompleted, {0x51, 0x56, 0x8B, 0xF1, 0x8D, 0x44, 0x24, 0x0C}, 8},
    {EventFlags, {0x51, 0x56, 0x8B, 0xF1, 0x8D, 0x44, 0x24, 0x0C}, 8},
    {MissionDescription, {0x56, 0x8B, 0x74, 0x24, 0x08, 0x56}, 6},
}};
}
