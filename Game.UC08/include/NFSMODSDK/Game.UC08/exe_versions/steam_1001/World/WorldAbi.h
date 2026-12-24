#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::world
{
// The complete thunk returns the address of the IRacer key in .rdata.
inline constexpr std::uintptr_t RacerInterfaceKey = 0x00402230;
inline constexpr std::uintptr_t RacerInterfaceName = 0x00BD992C;
inline constexpr std::uintptr_t QueryRacerInterfaceCall = 0x00611A13;
inline constexpr std::array<unsigned char, 6> RacerInterfaceKeyCode = {
    0xB8, 0x2C, 0x99, 0xBD, 0x00, 0xC3};

// Static bootstrap address inventory. Prefixes verify disk identity, not hook overwrite length or ABI.
inline constexpr std::uintptr_t EncounterDestroy = 0x0044DF70;
inline constexpr std::array<unsigned char, 8> EncounterDestroyPrefix = {
    0x6A, 0xFF, 0x68, 0x24, 0x39, 0xB9, 0x00, 0x64};
inline constexpr std::uintptr_t EncounterDeletingDestructor = 0x00452620;
inline constexpr std::uintptr_t FreeListNode = 0x005F5AF0;
inline constexpr std::array<unsigned char, 9> FreeListNodeBootstrapPrefix = {
    0x8B, 0x44, 0x24, 0x08, 0x3D, 0x00, 0x04, 0x00, 0x00};
inline constexpr std::uintptr_t EndAllPursuits = 0x00438C40;
inline constexpr std::array<unsigned char, 7> EndAllPursuitsBootstrapPrefix = {
    0x6A, 0xFF, 0x68, 0x48, 0x23, 0xB9, 0x00};
inline constexpr std::uintptr_t VehicleActive = 0x006EB010;
inline constexpr std::array<unsigned char, 8> VehicleActiveBootstrapPrefix = {
    0x33, 0xC0, 0x39, 0x81, 0xAC, 0x00, 0x00, 0x00};
inline constexpr std::uintptr_t DeactivateAI = 0x00425D80;
inline constexpr std::array<unsigned char, 9> DeactivateAIBootstrapPrefix = {
    0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0xF0, 0x11, 0x00, 0x00};
inline constexpr std::uintptr_t ReadInteger = 0x00519540;
inline constexpr std::array<unsigned char, 6> ReadIntegerBootstrapPrefix = {
    0x80, 0x79, 0x49, 0x00, 0x74, 0x11};
// Native event HUD queries DAL for the event type before checking its pursuit case.
inline constexpr std::uintptr_t HudEventTypeReadCall = 0x005CD016;
inline constexpr std::uintptr_t HudPursuitTypeCompare = 0x005CD039;
inline constexpr std::uintptr_t ReadIntegerDispatchReturn = 0x00519592;
inline constexpr std::uintptr_t EncounterService = 0x00455560;
inline constexpr std::array<unsigned char, 7> EncounterServiceBootstrapPrefix = {
    0x8B, 0x44, 0x24, 0x04, 0x3B, 0x41, 0x68};
// EncounterService receives the secondary interface at complete object +4 and
// calls cleanup with the complete object. The cleanup passes one IVehicle* to KeepVehicle.
inline constexpr std::size_t EncounterServiceInterfaceOffset = 0x04;
inline constexpr std::size_t ServiceIdentifier = 0x68;
inline constexpr std::uintptr_t EncounterServiceCleanupCall = 0x0045559A;
inline constexpr std::uintptr_t EncounterCleanup = 0x0044E730;
inline constexpr std::uintptr_t CleanupKeepVehicleCall = 0x0044E7A6;
inline constexpr std::array<unsigned char, 3> CleanupKeepVehicleArguments = {0x57, 0x8B, 0xCE};
inline constexpr std::array<unsigned char, 4> CleanupKeepVehicleDecision = {0x84, 0xC0, 0x75, 0x5B};
inline constexpr std::uintptr_t KeepVehicleDiscardReturn = 0x0041E60C;
inline constexpr std::uintptr_t KeepVehicleRetainReturn = 0x0041E685;
inline constexpr std::array<unsigned char, 8> EncounterServiceReturns = {
    0xC2, 0x08, 0x00, 0x32, 0xC0, 0xC2, 0x08, 0x00};
inline constexpr std::uintptr_t EncounterServiceReturn = 0x004555A2;
inline constexpr std::uintptr_t EncounterDestroyCall = 0x00452623;
inline constexpr std::array<unsigned char, 5> EncounterDestroyCallBootstrapPrefix = {
    0xE8, 0x48, 0xB9, 0xFF, 0xFF};
inline constexpr std::uintptr_t Spawn = 0x004526E0;
// Published in the constructor at complete object +40h. Spawn and lookup use this secondary interface.
inline constexpr std::uintptr_t EncounterManager = 0x00DE6DA4;
inline constexpr std::uintptr_t EncounterInterfaceVtable = 0x00BDE428;
inline constexpr std::uintptr_t EncounterManagerPublish = 0x004524A6;
inline constexpr std::uintptr_t EncounterVtableInstall = 0x00452510;
inline constexpr std::size_t EncounterInterfaceOffset = 0x40;
inline constexpr std::size_t SpawnSlot = 0x04;
inline constexpr std::size_t RequestDespawnSlot = 0x18;
inline constexpr std::size_t FindVehicleSlot = 0x20;
inline constexpr std::uintptr_t SpawnInterfaceAdjustment = 0x004527F9;
inline constexpr std::uintptr_t SpawnReturn = 0x0045282E;
inline constexpr std::uintptr_t FindVehicleReturns = 0x0042D60C;
inline constexpr std::uintptr_t FindPendingReturns = 0x0041E5ED;
inline constexpr std::uintptr_t RequestDespawnReturn = 0x0042D4F6;
inline constexpr std::array<unsigned char, 7> SpawnBootstrapPrefix = {
    0x6A, 0xFF, 0x68, 0x3B, 0x3D, 0xB9, 0x00};
inline constexpr std::uintptr_t FindVehicle = 0x0042D5E0;
inline constexpr std::array<unsigned char, 7> FindVehicleBootstrapPrefix = {
    0x56, 0x8B, 0x74, 0x24, 0x08, 0x33, 0xC0};
inline constexpr std::uintptr_t FindPending = 0x0041E5C0;
inline constexpr std::array<unsigned char, 6> FindPendingBootstrapPrefix = {
    0x8B, 0x54, 0x24, 0x04, 0x3B, 0x15};
inline constexpr std::uintptr_t RequestDespawn = 0x0042D4B0;
inline constexpr std::array<unsigned char, 8> RequestDespawnBootstrapPrefix = {
    0x56, 0x8B, 0x74, 0x24, 0x08, 0x83, 0xC1, 0xC0};
inline constexpr std::uintptr_t KeepVehicle = 0x0041E600;
inline constexpr std::array<unsigned char, 7> KeepVehicleBootstrapPrefix = {
    0x56, 0x8B, 0x74, 0x24, 0x08, 0x85, 0xF6};
inline constexpr std::uintptr_t HashString = 0x005F5050;
inline constexpr std::array<unsigned char, 6> HashStringBootstrapPrefix = {
    0x8B, 0x54, 0x24, 0x04, 0x85, 0xD2};
// Encounter automatic placement only. The position argument belongs to the live WRoadNav.
inline constexpr std::uintptr_t ProcessEncounterCall = 0x0045285B;
inline constexpr std::uintptr_t ProcessEncounter = 0x0044E1C0;
inline constexpr std::uintptr_t ResumeEncounter = 0x0044E1FA;
inline constexpr std::array<unsigned char, 11> ResumeEncounterCode = {
    0x8B, 0x7E, 0x60, 0x85, 0xFF, 0x0F, 0x85, 0xD1, 0, 0, 0};
inline constexpr std::uintptr_t EncounterResult = 0x00452860;
inline constexpr std::array<unsigned char, 6> EncounterResultCode = {0x84, 0xC0, 0x8B, 0x36, 0x74, 0x0B};
inline constexpr std::size_t EncounterLoader = 0x50;
inline constexpr std::size_t PendingName = 0x50;
inline constexpr std::size_t PendingVehicle = 0x60;
inline constexpr std::size_t PendingHandle = 0x68;
inline constexpr std::size_t PendingImmediate = 0x85;
inline constexpr std::size_t PendingRemoval = 0x84;
inline constexpr std::size_t PlaceSlot = 0x94;
inline constexpr std::uintptr_t Place = 0x006E04A0;
inline constexpr std::array<unsigned char, 8> PlacePrefix = {0x55,0x8B,0xEC,0x83,0xE4,0xF0,0x6A,0xFF};
inline constexpr std::uintptr_t AutoPlaceCall = 0x0044E551;
inline constexpr std::array<unsigned char, 4> AutoPlaceDecision = {0xFF,0xD0,0x84,0xC0};
inline constexpr std::uintptr_t AutoPlaceReturn = AutoPlaceCall + 2;
inline constexpr std::uintptr_t AutoPlacePosition = 0x0044E53B;
inline constexpr std::array<unsigned char, 8> PushPosition = {0x8D,0x94,0x24,0x70,0x01,0x00,0x00,0x52};
inline constexpr std::uintptr_t AutoPlaceNav = 0x0044E4DD;
inline constexpr std::array<unsigned char, 12> AdvanceNav = {
    0x8D,0x8C,0x24,0xE0,0x00,0x00,0x00,0xE8,0xC7,0x22,0x45,0x00};
inline constexpr std::uintptr_t AdvanceRoad = 0x008A07B0;
inline constexpr std::array<unsigned char, 8> AdvancePrefix = {0x83,0xEC,0x08,0x56,0x8B,0xF1,0x80,0x7E};
inline constexpr std::size_t NavValid = 0x58;
inline constexpr std::size_t NavPosition = 0x98;
inline constexpr std::size_t NavHeading = 0xBC;
inline constexpr std::uintptr_t SpawnRequestConstructor = 0x0043EAB0;
inline constexpr std::uintptr_t ConstructSpawnRequestCall = 0x004527A5;
inline constexpr std::uintptr_t HashSpawnRequestNameCall = 0x0043EB0C;
inline constexpr std::uintptr_t SpawnRequestNameHashStore = 0x0043EB19;
inline constexpr std::uintptr_t HashStringReturns = 0x005F507E;
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::world
