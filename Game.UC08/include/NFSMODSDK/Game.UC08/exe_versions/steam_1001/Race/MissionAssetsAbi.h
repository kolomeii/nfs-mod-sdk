#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::mission_assets
{
inline constexpr std::uintptr_t InitGameplayStageVtable = 0x00BFBA9C;
inline constexpr std::size_t InitGameplayStageRunSlot = 0x04;
inline constexpr std::uintptr_t InitGameplayStageRun = 0x005F7900;
inline constexpr std::uintptr_t BootGameplayCall = 0x005F7905;
inline constexpr std::uintptr_t StockGameplayPath = 0x00BFBAC0;
inline constexpr std::uintptr_t LoadGameplay = 0x00637F70;
inline constexpr std::uintptr_t GlobalGameplayManager = 0x00D9B7E4;
inline constexpr std::uintptr_t GameplayManagerStore = 0x00637FCC;
inline constexpr std::array<unsigned char, 8> LoadGameplaySignature = {0x6A, 0xFF, 0x68, 0x08, 0x57, 0xBA, 0x00, 0x64};

// GRaceType.NumTypes is assigned before the final lua_settop(L, -2).
inline constexpr std::uintptr_t FinishRaceTypeRegistrationCall = 0x0065C060;
inline constexpr std::uintptr_t RaceTypeTableName = 0x00C01424;
inline constexpr std::uintptr_t RaceTypeCountName = 0x00C0136C;
inline constexpr std::uintptr_t RaceTypeCount = 0x00C01368;
inline constexpr std::uintptr_t LuaPushString = 0x00A23DE0;
inline constexpr std::uintptr_t LuaPushNumber = 0x00A23D80;
inline constexpr std::uintptr_t LuaSetTable = 0x00A24160;
inline constexpr std::uintptr_t LuaSetTop = 0x00A239C0;
inline constexpr std::array<unsigned char, 7> LuaPushStringSignature = {0x55, 0x8B, 0x6C, 0x24, 0x0C, 0x85, 0xED};
inline constexpr std::array<unsigned char, 8> LuaPushNumberSignature = {0x8B, 0x44, 0x24, 0x04, 0xD9, 0x44, 0x24, 0x08};
inline constexpr std::array<unsigned char, 9> LuaSetTableSignature = {0x8B, 0x4C, 0x24, 0x08, 0x56, 0x8B, 0x74, 0x24, 0x08};
inline constexpr std::array<unsigned char, 10> LuaSetTopSignature = {0x8B, 0x4C, 0x24, 0x08, 0x85, 0xC9, 0x8B, 0x44, 0x24, 0x04};
}
