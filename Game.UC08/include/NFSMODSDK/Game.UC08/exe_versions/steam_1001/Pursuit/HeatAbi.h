#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::heat
{
inline constexpr std::uintptr_t PerpetratorKey = 0x00402240;
inline constexpr std::uintptr_t PerpetratorName = 0x00BD9934;
inline constexpr std::uintptr_t GetHeat = 0x006095C0;
inline constexpr std::uintptr_t SetHeat = 0x00432D90;
inline constexpr std::uintptr_t HumanPerpetrator = 0x00BDD6B4;
inline constexpr std::uintptr_t RacerPerpetrator = 0x00BDC2BC;
inline constexpr std::uintptr_t RacecarPerpetrator = 0x00BDC60C;
inline constexpr std::uintptr_t Perpetrator = 0x00BDBF8C;
inline constexpr std::size_t PerpetratorInterface = 0x1388;
inline constexpr std::size_t GetHeatSlot = 0x04;
inline constexpr std::size_t SetHeatSlot = 0x08;
inline constexpr std::size_t Heat = 0x14;

inline constexpr std::array<unsigned char, 6> PerpetratorKeyCode = {0xB8, 0x34, 0x99, 0xBD, 0x00, 0xC3};
inline constexpr std::array<unsigned char, 4> GetHeatCode = {0xD9, 0x41, 0x14, 0xC3};
inline constexpr std::array<unsigned char, 7> SetHeatPrefix = {0x6A, 0xFF, 0x68, 0xA8, 0xAE, 0xB9, 0x00};
inline constexpr std::uintptr_t QueryPerpetratorCall = 0x0043E2DE;
inline constexpr std::uintptr_t CallGetHeat = 0x0043E2ED;
inline constexpr std::uintptr_t CallSetHeat = 0x0043E329;
inline constexpr std::uintptr_t SetHeatStore = 0x00432EE0;
inline constexpr std::uintptr_t SetHeatReturn = 0x00432F03;

inline constexpr std::uintptr_t HumanVtable = 0x00BDD954;
inline constexpr std::size_t HumanUpdateSlot = 0x28;
inline constexpr std::uintptr_t HumanUpdate = 0x0043C310;
inline constexpr std::array<unsigned char, 6> HumanUpdatePrefix = {0x51, 0x53, 0x56, 0x57, 0x8B, 0xF9};
inline constexpr std::uintptr_t HumanUpdateEarlyReturn = 0x0043C448;
inline constexpr std::uintptr_t HumanUpdateReturn = 0x0043C538;
inline constexpr std::uintptr_t HeatUpNotificationCall = 0x00432ED1;
inline constexpr std::uintptr_t HeatUpNotificationName = 0x00BDB7B0;
inline constexpr std::uintptr_t HeatUpNotification = 0x0040CE90;
inline constexpr std::array<unsigned char, 8> HeatUpNotificationPrefix = {0x8B, 0x44, 0x24, 0x04, 0x56, 0x50, 0x8B, 0xF1};
inline constexpr std::uintptr_t HeatUpNotificationReturn = 0x0040CEA9;

inline constexpr std::uintptr_t PursuitVtable = 0x00BDE568;
inline constexpr std::uintptr_t VehicleGetAI = 0x0061D200;
inline constexpr std::uintptr_t AIGetPursuit = 0x00442320;
inline constexpr std::uintptr_t RacerVehicleAI = 0x00BDC38C;
inline constexpr std::uintptr_t RacecarVehicleAI = 0x00BDC6DC;
inline constexpr std::uintptr_t HumanVehicleAI = 0x00BDD784;
inline constexpr std::size_t VehicleAISlot = 0xDC;
inline constexpr std::size_t AIPursuitSlot = 0xC0;
inline constexpr std::size_t VehicleAIInterface = 0x44;
inline constexpr std::size_t PursuitTarget = 0xCC;
inline constexpr std::size_t PursuitBaseHeat = 0xF0;
inline constexpr std::size_t PursuitHeat = 0xF4;
inline constexpr std::size_t PursuitMaximumHeat = 0xF8;
inline constexpr std::uintptr_t SetPursuitHeat = 0x00418210;
inline constexpr std::uintptr_t SetPursuitHeatStore = 0x00418228;
inline constexpr std::uintptr_t SetPursuitHeatReturn = 0x0041828D;
inline constexpr std::uintptr_t UpdatePursuitLevelCall = 0x00418275;
inline constexpr std::uintptr_t UpdatePursuitLevel = 0x00417E40;
inline constexpr std::uintptr_t ReadPursuitTarget = 0x004182AC;
inline constexpr std::uintptr_t InitializePursuitHeatCall = 0x00423C6B;
inline constexpr std::uintptr_t PursuitHeatEscalationCall = 0x004534F9;
inline constexpr std::uintptr_t PursuitEscalationJumpCall = 0x004188B7;
inline constexpr std::array<unsigned char, 4> VehicleGetAICode = {0x8B, 0x41, 0x48, 0xC3};
inline constexpr std::array<unsigned char, 7> AIGetPursuitCode = {0x8B, 0x81, 0xF4, 0x11, 0x00, 0x00, 0xC3};
inline constexpr std::array<unsigned char, 9> SetPursuitHeatPrefix = {
    0xF3, 0x0F, 0x10, 0x4C, 0x24, 0x04, 0x56, 0x8B, 0xF1};
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::heat
