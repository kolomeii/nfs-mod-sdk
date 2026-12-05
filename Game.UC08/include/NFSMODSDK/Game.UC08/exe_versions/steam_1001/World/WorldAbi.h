#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::world
{
// The complete thunk returns the address of the IRacer key in .rdata.
inline constexpr std::uintptr_t RacerInterfaceKey = 0x00402230;
inline constexpr std::uintptr_t RacerInterfaceName = 0x00BD992C;
inline constexpr std::array<unsigned char, 6> RacerInterfaceKeyCode = {
    0xB8, 0x2C, 0x99, 0xBD, 0x00, 0xC3};

// Static bootstrap address inventory. Prefixes verify disk identity, not hook overwrite length or ABI.
inline constexpr std::uintptr_t EncounterDestroy = 0x0044DF70;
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
inline constexpr std::uintptr_t EncounterService = 0x00455560;
inline constexpr std::array<unsigned char, 7> EncounterServiceBootstrapPrefix = {
    0x8B, 0x44, 0x24, 0x04, 0x3B, 0x41, 0x68};
inline constexpr std::uintptr_t EncounterDestroyCall = 0x00452623;
inline constexpr std::array<unsigned char, 5> EncounterDestroyCallBootstrapPrefix = {
    0xE8, 0x48, 0xB9, 0xFF, 0xFF};
inline constexpr std::uintptr_t Spawn = 0x004526E0;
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
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::world
