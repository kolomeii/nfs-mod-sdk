#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::world_map
{
namespace address
{
inline constexpr std::uintptr_t CreatePlayerIcon = 0x0057AF10;
inline constexpr std::uintptr_t CreatePoliceIcons = 0x0057B440;
inline constexpr std::uintptr_t CreateEventIcons = 0x005B8A70;
inline constexpr std::uintptr_t FindEvent = 0x00621450;
inline constexpr std::uintptr_t FindEventCall = 0x005B8BCD;
inline constexpr std::uintptr_t EventCompleted = 0x0057BAE0;
inline constexpr std::uintptr_t EventCompletedCall = 0x005B8C9D;
inline constexpr std::uintptr_t EventFlags = 0x0057BAA0;
inline constexpr std::uintptr_t EventFlagsCall = 0x005B8CAB;
inline constexpr std::uintptr_t CreateFreeroamIcons = 0x0057B060;
inline constexpr std::uintptr_t ConstructItem = 0x0056D240;
inline constexpr std::uintptr_t ConstructBinding = 0x0055ADF0;
inline constexpr std::uintptr_t InvokeScreen = 0x0055AB80;
inline constexpr std::uintptr_t BuildEventIcon = 0x005A2F00;
inline constexpr std::uintptr_t BuildEventIconCall = 0x005B8F46;
inline constexpr std::uintptr_t BuildSelectedEventIconCall = 0x005BDC89;
inline constexpr std::uintptr_t CreateEventSymbolCall = 0x005A320A;
inline constexpr std::uintptr_t LoadAptPackage = 0x0083B6B0;
// Event details (SetEventInfoMissionView) text from an "Ennn" ID; unknown numbers get language hash 0.
inline constexpr std::uintptr_t MissionDescription = 0x005948F0;
inline constexpr std::uintptr_t MissionDescriptionCall = 0x005BD424; // Only caller.
inline constexpr std::uintptr_t Allocate = 0x005F6300;
inline constexpr std::uintptr_t Allocator = 0x00DB90A0;
inline constexpr std::uintptr_t PoliceVehicles = 0x00DFD2EC;
inline constexpr std::uintptr_t PoliceVehicleCount = 0x00DFD2F4;
inline constexpr std::uintptr_t HelicopterClass = 0x00DFAC78;
inline constexpr std::uintptr_t VehicleActive = 0x006EAF10;
inline constexpr std::uintptr_t VehicleClass = 0x00842940;
inline constexpr std::uintptr_t ProjectDistrict = 0x0054C750;
inline constexpr std::uintptr_t ProjectWorld = 0x0054CB70;
inline constexpr std::uintptr_t ProjectDirection = 0x0054C8D0;
inline constexpr std::uintptr_t GetIconSize = 0x0054C3B0;
}
inline constexpr std::array<std::uintptr_t, 2> ScreenVtables = {0x00BF4A3C, 0x00BF4BA4};
namespace layout
{
inline constexpr std::size_t CreatePlayerIcon = 0xB4;
inline constexpr std::size_t CreatePoliceIcons = 0xD0;
inline constexpr std::size_t CreateEventIcons = 0xBC;
inline constexpr std::size_t CreateFreeroamIcons = 0xC4;
inline constexpr std::size_t ProjectPosition = 0xA8;
inline constexpr std::size_t ProjectDirection = 0xAC;
inline constexpr std::size_t GetIconSize = 0xB8;
inline constexpr std::size_t Movie = 0x54;
inline constexpr std::size_t ItemList = 0xD8;
inline constexpr std::size_t IconSerial = 0xE8;
inline constexpr std::size_t ItemSize = 0xC4;
inline constexpr std::size_t BindingSize = 0x84;
inline constexpr std::size_t ItemNode = 0x04;
inline constexpr std::size_t NodeNext = 0x00;
inline constexpr std::size_t NodePrevious = 0x04;
inline constexpr std::size_t VehicleClass = 0x60;
inline constexpr std::size_t VehicleActive = 0xB4;
}
enum class Icon : unsigned
{
    Racer = 8,
    Police = 64,
    Helicopter = 128
};
inline constexpr unsigned RacerSizeKind = 4; // Stock racer builder uses the player size.
inline constexpr char CreateChildIcon[] = "CreateChildIcon";
inline constexpr char PoliceSymbol[] = "mcInEventIconPursuitCop";
inline constexpr char HelicopterSymbol[] = "mcInEventIconHelicopter";
inline constexpr char RacerSymbol[] = "mcInEventIconRacerRacing";
inline constexpr char InterceptorSymbol[] = "pc_interceptor_icon_mc";
inline constexpr std::array<const char*, 2> MapMovies = {"DistrictView", "WorldView"};
inline constexpr std::array<const char*, 2> InterceptorMapMovies = {
    "PoliceCareerDistrictMap.swf", "PoliceCareerWorldMap.swf"};
inline constexpr char IconNameFormat[] = "mciEventIcon%u";
inline constexpr char IconPathFormat[] = "mciEventIconHolder.%s";
inline constexpr std::array<vehicle::EntrySignature, 20> EntrySignatures = {{
    {address::MissionDescription, {0x56, 0x8B, 0x74, 0x24, 0x08, 0x56}, 6},
    {address::BuildEventIcon, {0x81, 0xEC, 0x44, 0x01, 0x00, 0x00}, 6},
    {address::LoadAptPackage, {0x6A, 0xFF, 0x68, 0xA2, 0x75, 0xBB, 0x00}, 7},
    {address::FindEvent, {0x83, 0xEC, 0x08, 0x53, 0x8B, 0x5C, 0x24, 0x10}, 8},
    {address::EventCompleted, {0xFF, 0x25, 0x80, 0x17, 0xDA, 0x01}, 6},
    {address::EventFlags, {0xFF, 0x25, 0x3C, 0x07, 0xDA, 0x01}, 6},
    {address::CreateEventIcons, {0x6A, 0xFF, 0x68, 0x88, 0xF5, 0xB9, 0x00}, 7},
    {address::CreateFreeroamIcons, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, 6},
    {address::CreatePlayerIcon, {0x6A, 0xFF, 0x68, 0xA5, 0xC3, 0xB9, 0x00}, 7},
    {address::CreatePoliceIcons, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, 6},
    {address::ConstructItem, {0x8B, 0x44, 0x24, 0x0C, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x18}, 10},
    {address::ConstructBinding, {0xFF, 0x25, 0x88, 0xCD, 0xD9, 0x01}, 6},
    {address::InvokeScreen, {0x81, 0xEC, 0x08, 0x02, 0x00, 0x00}, 6},
    {address::Allocate, {0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C}, 6},
    {address::VehicleActive, {0x33, 0xC0, 0x39, 0x81, 0xAC, 0x00, 0x00, 0x00}, 8},
    {address::VehicleClass, {0x8D, 0x41, 0x60, 0xC3}, 4},
    {address::ProjectDistrict, {0x83, 0xEC, 0x18, 0x56}, 4},
    {address::ProjectWorld, {0x83, 0xEC, 0x08, 0x56, 0x8B, 0x74, 0x24, 0x10}, 8},
    {address::ProjectDirection, {0x8B, 0x44, 0x24, 0x04, 0xD9, 0x40, 0x04}, 7},
    {address::GetIconSize, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x8B, 0x01}, 8},
}};
} // namespace NFSMODSDK::UC08::world_map
