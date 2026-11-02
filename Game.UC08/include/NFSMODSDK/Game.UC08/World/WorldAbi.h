#pragma once

#include <NFSMODSDK/Game.UC08/ExecutableProfile.h>
#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::world
{
namespace address
{
inline constexpr std::uintptr_t ReadInteger = NFSMODSDK::UC08::address::GetDALInt;
inline constexpr std::uintptr_t EncounterManager = 0x00DFAB24;
inline constexpr std::uintptr_t EncounterInterfaceVtable = 0x00BDF428;
inline constexpr std::uintptr_t EncounterServiceSlot = 0x00BDF494;
inline constexpr std::uintptr_t EncounterService = 0x004556A0;
inline constexpr std::uintptr_t EncounterDestroyCall = 0x00452763;
inline constexpr std::uintptr_t EncounterDestroy = 0x0044E0B0;
inline constexpr std::uintptr_t Spawn = 0x00452820;
inline constexpr std::uintptr_t FindVehicle = 0x0042D710;
inline constexpr std::uintptr_t FindPending = 0x0041E6A0;
inline constexpr std::uintptr_t RequestDespawn = 0x0042D5E0;
inline constexpr std::uintptr_t CleanupKeepVehicleCall = 0x0044E8E6;
inline constexpr std::uintptr_t KeepVehicle = 0x0041E6E0;
inline constexpr std::uintptr_t RaceManager = 0x00DFAB48;
inline constexpr std::uintptr_t HashString = 0x005F50C0;
inline constexpr std::uintptr_t RacerInterfaceKey = 0x004022D0;
inline constexpr std::uintptr_t CopInterfaceVtable = 0x00BDC9DC;
inline constexpr std::uintptr_t EndAllPursuits = 0x00438E80;
inline constexpr std::uintptr_t PoliceVehicles = 0x00DFD2EC;
inline constexpr std::uintptr_t PoliceVehicleCount = 0x00DFD2F4;
inline constexpr std::uintptr_t VehicleActive = 0x006EAF10;
inline constexpr std::uintptr_t DeactivateAI = 0x00425E60;
inline constexpr std::uintptr_t FreeListNode = 0x005F5AB0;
inline constexpr std::uintptr_t Allocator = 0x00DB90A0;
} // namespace address
namespace layout
{
inline constexpr std::size_t EncounterInterface = 0x40;
// 41E6A0 returns the request payload (list node +8), copied by 43EB20
// and read immediately before placement at 44E436..44E4C4.
inline constexpr std::size_t SpawnRequestPosition = 0x6C;
inline constexpr std::size_t SpawnRequestHeading = 0x78;
inline constexpr std::size_t ServiceInterface = 0x04;
inline constexpr std::size_t VehiclePosition = 0x0C;
inline constexpr std::size_t VehicleAI = 0xDC;
inline constexpr std::size_t VehicleSimable = 0x04;
inline constexpr std::size_t AIPursuit = 0xC0;
inline constexpr std::size_t ServiceIdentifier = 0x68;
inline constexpr std::size_t AIDeactivate = 0xB0;
inline constexpr std::size_t CopPendingSpawns = 0x1B0; // Relative to ICopMgr (+40).
inline constexpr std::size_t CopBreakerZones = 0x2C;
inline constexpr std::size_t ListNext = 0x00;
inline constexpr std::size_t ListPrevious = 0x04;
inline constexpr std::size_t ListCount = 0x08;
inline constexpr unsigned CopSpawnNodeSize = 0x58;
inline constexpr unsigned BreakerZoneNodeSize = 0x1C;
} // namespace layout
// DriverClass -> component registration at BC4439..BC44C9: 3 is
// AIVehicleRacecar, 2 AIVehicleCopCar, 1 AIVehicleTraffic, 0 AIVehicleHuman.
inline constexpr unsigned RacerDriverClass = 3;
inline constexpr unsigned EventTypeField = 0xBC2;
inline constexpr unsigned FreeroamEventType = 0;
inline constexpr unsigned PursuitEventType = 9;
inline constexpr char RacerGoal[] = "AIGoalRacer";
inline constexpr std::array<vehicle::EntrySignature, 14> EntrySignatures = {{
    {address::FreeListNode, {0x8B, 0x44, 0x24, 0x08, 0xE9, 0xE2, 0x9B, 0xEC, 0xFF}, 9},
    {address::EndAllPursuits, {0x6A, 0xFF, 0x68, 0x78, 0x26, 0xB9, 0x00}, 7},
    {address::VehicleActive, {0x33, 0xC0, 0x39, 0x81, 0xAC, 0x00, 0x00, 0x00}, 8},
    {address::DeactivateAI, {0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0xF0, 0x11, 0x00, 0x00}, 9},
    {address::ReadInteger, {0x80, 0x79, 0x49, 0x00, 0x74, 0x11}, 6},
    {address::EncounterService, {0x8B, 0x44, 0x24, 0x04, 0x3B, 0x41, 0x68}, 7},
    {address::EncounterDestroyCall, {0xE8, 0x48, 0xB9, 0xFF, 0xFF}, 5},
    {address::Spawn, {0x6A, 0xFF, 0x68, 0xDB, 0x3F, 0xB9, 0x00}, 7},
    {address::FindVehicle, {0x56, 0x8B, 0x74, 0x24, 0x08, 0x33, 0xC0}, 7},
    {address::FindPending, {0x8B, 0x54, 0x24, 0x04, 0x3B, 0x15}, 6},
    {address::RequestDespawn, {0x56, 0x8B, 0x74, 0x24, 0x08, 0x83, 0xC1, 0xC0}, 8},
    {address::KeepVehicle, {0x56, 0x8B, 0x74, 0x24, 0x08, 0x85, 0xF6}, 7},
    {address::HashString, {0x8B, 0x54, 0x24, 0x04, 0x85, 0xD2}, 6},
    {address::RacerInterfaceKey, {0xB8, 0x2C, 0xA9, 0xBD, 0x00, 0xC3}, 6},
}};
} // namespace NFSMODSDK::UC08::world
