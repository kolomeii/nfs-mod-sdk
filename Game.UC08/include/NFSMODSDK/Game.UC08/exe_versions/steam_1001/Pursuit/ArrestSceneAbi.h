#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::arrest_scene
{
// PVehicle's IVehicle interface. Only the normal driving state may be suspended.
// Both no-argument methods delegate to the native state transition at slot +38.
inline constexpr std::size_t StateSlot = 0x3C;
inline constexpr std::size_t ChangeStateSlot = 0x38;
inline constexpr std::size_t ActivateSlot = 0xAC;
inline constexpr std::size_t DeactivateSlot = 0xB0;
// 006F0385..006F03DA registers state-zero IVehicles in list 8.
inline constexpr std::uintptr_t InactiveVehicles = 0x00DE978C;
inline constexpr std::uintptr_t InactiveCount = 0x00DE9794;
inline constexpr unsigned Driving = 1;
inline constexpr unsigned Inactive = 0;
inline constexpr std::uintptr_t ReadState = 0x006EB020;
inline constexpr std::array<unsigned char, 7> ReadStateCode = {0x8B,0x81,0xAC,0x00,0x00,0x00,0xC3};
inline constexpr std::uintptr_t ChangeState = 0x006F33A0;
inline constexpr std::array<unsigned char, 8> ChangeStatePrefix = {0x53,0x8B,0x5C,0x24,0x08,0x56,0x8B,0xF1};
inline constexpr std::uintptr_t Activate = 0x006CC130;
inline constexpr std::array<unsigned char, 19> ActivateCode = {
    0x83,0xB9,0xAC,0x00,0x00,0x00,0x00,0x75,0x09,0x8B,0x01,0x8B,0x50,0x38,0x6A,0x01,0xFF,0xD2,0xC3};
inline constexpr std::uintptr_t Deactivate = 0x006CC150;
inline constexpr std::array<unsigned char, 10> DeactivateCode = {
    0x8B,0x01,0x8B,0x50,0x38,0x6A,0x00,0xFF,0xD2,0xC3};

// Busted listener 004608A0 selects a scene from the location-specific table.
inline constexpr std::uintptr_t Selector = 0x00D20EF4;
inline constexpr std::uintptr_t BustedSettings = 0x00D20EF8;
inline constexpr std::size_t SceneList = 0x60C;
inline constexpr std::size_t SceneCount = 0x80C;
inline constexpr std::uintptr_t SceneDatabase = 0x00D826C0;
inline constexpr std::uintptr_t LocalVehicles = 0x00DE93D4;
inline constexpr std::uintptr_t LocalVehicleCount = 0x00DE93DC;

// AIPursuit::Service passes the same pursuitlevels instance to the meters
// (0045408E) and to the busted event producer (00454606, event +0x14).
inline constexpr unsigned UnitTypeAttribute = 0xB387B0F2;
inline constexpr std::uintptr_t ReadUnitType = 0x00454606;
inline constexpr std::array<unsigned char, 11> ReadUnitTypeCode = {
    0x8B, 0x8E, 0x0C, 0x01, 0x00, 0x00, 0x68, 0xF2, 0xB0, 0x87, 0xB3};
inline constexpr std::uintptr_t MatchUnitType = 0x0045F3D2;
inline constexpr std::array<unsigned char, 9> MatchUnitTypeCode = {
    0x8B, 0x08, 0x8B, 0x54, 0x24, 0x14, 0x3B, 0x4A, 0x2C};

// 004608D6 copies the event's unit type into the selector before SelectScene.
struct SceneSelector
{
    std::array<unsigned char, 0x28> prefix;
    int index;
    unsigned unitType;
};
static_assert(offsetof(SceneSelector, unitType) == 0x2C);

// Stock location sets in the NIS database, in unit type order.
inline constexpr std::array<const char*, 5> CityScenes{
    "CivicCity01", "StateCity01", "SstateCity01", "FedCity01", "SUVCity01"};

// NISActivity implements INIS at +0x40. Its constructor publishes the interface.
inline constexpr std::uintptr_t CurrentInterface = 0x0127995C;
inline constexpr std::uintptr_t InterfaceKey = 0x004559D0;
inline constexpr std::array<unsigned char, 6> InterfaceKeyPrefix = {0xB8, 0x20, 0xE8, 0xBD, 0x00, 0xC3};
inline constexpr std::uintptr_t InterfaceTable = 0x00C248B4;
inline constexpr std::size_t PlaySlot = 0x0C;
inline constexpr std::size_t InterfaceOffset = 0x40;
inline constexpr std::size_t ActivityInterfaces = 0x04;
inline constexpr std::uintptr_t BindExistingCall = 0x007BD333;
inline constexpr std::uintptr_t BindLocalCall = 0x007BD6E4;
inline constexpr std::uintptr_t SetOriginCall = 0x007BE36D;

inline constexpr std::uintptr_t IsOnline = 0x00402B00;
inline constexpr std::array<unsigned char, 8> IsOnlinePrefix = {0xA1, 0x88, 0x54, 0xDE, 0x00, 0x85, 0xC0, 0x74};
inline constexpr std::uintptr_t SelectScene = 0x0045F2F0;
inline constexpr std::array<unsigned char, 8> SelectScenePrefix = {0x6A, 0xFF, 0x68, 0xEB, 0x40, 0xB9, 0x00, 0x64};
inline constexpr std::uintptr_t HasScene = 0x004605A0;
inline constexpr std::array<unsigned char, 8> HasScenePrefix = {0x83, 0xEC, 0x08, 0x8B, 0x44, 0x24, 0x0C, 0x56};
inline constexpr std::uintptr_t HashName = 0x005F5050;
inline constexpr std::array<unsigned char, 8> HashNamePrefix = {0x8B, 0x54, 0x24, 0x04, 0x85, 0xD2, 0x74, 0x27};
inline constexpr std::uintptr_t CreateActivity = 0x0041C4F0;
inline constexpr std::array<unsigned char, 8> CreateActivityPrefix = {0xA1, 0xE8, 0x6D, 0xDE, 0x00, 0x85, 0xC0, 0x74};
inline constexpr std::uintptr_t QueryInterface = 0x005F6700;
inline constexpr std::array<unsigned char, 8> QueryInterfacePrefix = {0x83, 0xEC, 0x08, 0x56, 0x8B, 0x71, 0x04, 0x8B};
inline constexpr std::uintptr_t Play = 0x007C41A0;
inline constexpr std::array<unsigned char, 8> PlayPrefix = {0x6A, 0xFF, 0x68, 0x55, 0x4A, 0xBB, 0x00, 0x64};
inline constexpr std::uintptr_t BindVehicle = 0x007B76F0;
inline constexpr std::array<unsigned char, 8> BindVehiclePrefix = {0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x24, 0x8B, 0x50};
inline constexpr std::uintptr_t SetOrigin = 0x007B7D90;
inline constexpr std::array<unsigned char, 8> SetOriginPrefix = {0x81, 0xEC, 0xB0, 0x00, 0x00, 0x00, 0x8B, 0x84};
}
