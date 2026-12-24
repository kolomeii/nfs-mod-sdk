#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit_controller
{
inline constexpr std::uintptr_t CopManager = 0x00DE6DAC;
// AICopManager passes borrowed IVehicle* vectors to its cache and service cleanup.
inline constexpr std::uintptr_t ReleaseUnits = 0x0041DDB0;
inline constexpr std::array<std::uintptr_t, 2> ReleaseUnitCalls{0x00437E21, 0x00438629};
inline constexpr std::array<unsigned char, 10> ReleasePrefix{0x51,0x53,0x8B,0x5C,0x24,0x0C,0x8B,0x43,0x0C,0x57};
struct UnitVector
{
    void* table;
    void** items;
    unsigned capacity;
    unsigned count;
};
inline constexpr std::uintptr_t CopVtable = 0x00BDB9DC;
inline constexpr std::size_t CopInterface = 0x40;
inline constexpr std::uintptr_t CopManagerPublish = 0x0043D946;
inline constexpr std::uintptr_t CopVtableInstall = 0x0043D9AA;
inline constexpr std::size_t StartPlayerSlot = 0x3C;
inline constexpr std::uintptr_t StartPlayer = 0x0043E260;
inline constexpr std::uintptr_t StartPlayerReturn = 0x0043E601;
inline constexpr std::uintptr_t HumanVehicleAIVtable = 0x00BDD784;
inline constexpr std::size_t HumanVehicleAIInterface = 0x44;
inline constexpr std::uintptr_t SetVehiclePursuit = 0x00425770;
inline constexpr std::uintptr_t SetVehiclePursuitReturn = 0x004257A9;
inline constexpr std::uintptr_t SetVehiclePursuitNoListenerReturn = 0x004257B7;
inline constexpr std::size_t AIToSimableField = 0x18;
inline constexpr std::array<unsigned char, 9> StartPlayerPrefix = {
    0x83, 0xEC, 0x58, 0xF3, 0x0F, 0x2A, 0x44, 0x24, 0x5C};
inline constexpr std::array<unsigned char, 6> SetVehiclePursuitPrefix = {
    0x56, 0x8B, 0xF1, 0x8B, 0x46, static_cast<unsigned char>(-AIToSimableField)};
inline constexpr std::uintptr_t FindOrCreate = 0x0043E6C0;
inline constexpr std::uintptr_t FindOrCreateCall = 0x0043EA7B;
inline constexpr std::uintptr_t FindOrCreateReturn = 0x0043E7BA;
inline constexpr std::uintptr_t AttachOffenderCall = 0x0043E7AB;
inline constexpr std::size_t AISetPursuitSlot = 0xC4;
inline constexpr std::uintptr_t ClearSuppression = 0x00410F00;
inline constexpr std::size_t ClearSuppressionSlot = 0x30;
inline constexpr std::uintptr_t EnablePolice = 0x004035C0;
inline constexpr std::size_t EnablePoliceSlot = 0x38;
inline constexpr std::uintptr_t EnablePoliceCall = 0x00410F45;
inline constexpr std::size_t SuppressionTime = 0x64;
inline constexpr std::size_t PoliceEnabled = 0x70;
inline constexpr std::uintptr_t IsOver = 0x00432160;
inline constexpr std::size_t State = 0x2A8;
inline constexpr std::size_t CopCount = 0x50;
inline constexpr std::uintptr_t CanSpawnPolice = 0x00410EA0;
inline constexpr std::size_t CanSpawnPoliceSlot = 0x0C;
inline constexpr std::uintptr_t CanPursueAIVehicles = 0x0041DA80;
inline constexpr std::size_t CanPursueAIVehiclesSlot = 0x28;
inline constexpr std::uintptr_t PatrolReadCopManager = 0x00433C43;
inline constexpr std::uintptr_t PatrolAICandidatesReturn = 0x00433C54;
inline constexpr std::uintptr_t PatrolHumanListRead = 0x00433C0C;
inline constexpr std::uintptr_t PatrolOtherListRead = 0x00433C58;
inline constexpr std::uintptr_t VehicleList = 0x00DE93D4;
inline constexpr std::uintptr_t OtherVehicleList = 0x00DE967C;
inline constexpr std::size_t VehicleListCount = 0x08;
inline constexpr std::uintptr_t SpawnPoliceDispatch = 0x0043E595;
inline constexpr std::uintptr_t CanSpawnPoliceSuccess = 0x00410EF4;
inline constexpr std::uintptr_t CanPursueAIResults = 0x0041DAEB;
inline constexpr std::array<unsigned char, 9> CanSpawnPolicePrefix = {
    0x56, 0x8B, 0xF1, 0x8B, 0x06, 0x8B, 0x50, 0x08, 0xFF};
inline constexpr std::array<unsigned char, 9> CanPursueAIVehiclesPrefix = {
    0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0xC8, 0x6D, 0xDE, 0x00};
inline constexpr std::array<unsigned char, 7> FindOrCreatePrefix = {0x53, 0x8B, 0x5C, 0x24, 0x08, 0x55, 0x56};
inline constexpr std::array<unsigned char, 8> ClearSuppressionPrefix = {0x80, 0x7C, 0x24, 0x04, 0x00, 0x56, 0x8B, 0xF1};
inline constexpr std::array<unsigned char, 6> IsOverPrefix = {0x8B, 0x81, 0xCC, 0x00, 0x00, 0x00};
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit_controller
