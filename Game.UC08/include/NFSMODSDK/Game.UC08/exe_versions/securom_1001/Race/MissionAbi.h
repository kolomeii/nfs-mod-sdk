#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::mission
{
// nfs.exe 6caed72e...95b4, PE32/i386. See interceptor-flow and event-sequences evidence.
namespace address
{
inline constexpr std::uintptr_t BootGameplayCall = 0x005F77C5;
inline constexpr std::uintptr_t LoadGameplay = 0x00637E40;
inline constexpr std::uintptr_t GlobalGameplayManager = 0x00DAF564;
inline constexpr std::uintptr_t CurrentHub = 0x00DAF6F4;
inline constexpr std::uintptr_t CareerHubVtable = 0x00BFFD0C;
inline constexpr std::uintptr_t StartEventFromKey = 0x00633550;
inline constexpr std::uintptr_t EventDatabase = 0x00DAF6A4;
inline constexpr std::uintptr_t FindEventParameters = 0x005FD6A0;
inline constexpr std::uintptr_t GlobalResourceAllocator = 0x00D4752C;
// Native GMW2Game teleport route (caller 629E1C) streams and places the local player.
inline constexpr std::uintptr_t PlaceLocalPlayer = 0x007C2900;
inline constexpr std::uintptr_t PlacementStreamingContext = 0x0128CDFC;
inline constexpr std::uintptr_t GetStartPosition = 0x0063B160;
inline constexpr std::uintptr_t GetStartForward = 0x0063B280;
inline constexpr std::uintptr_t Status = 0x00DFAB4C;
inline constexpr std::uintptr_t StatusVtable = 0x00BFFC04;
inline constexpr std::uintptr_t ParametersVtable = 0x00BFE744;
inline constexpr std::uintptr_t InitializeStatusSlot = 0x00BFFBD4;
inline constexpr std::uintptr_t InitializeStatus = 0x006391E0;
inline constexpr std::uintptr_t SendScriptMessage = 0x00600DE0;
inline constexpr std::uintptr_t GameStatus = 0x00DFAB44;
inline constexpr std::uintptr_t GameStatusVtable = 0x00BFF7CC; // RTTI: GGameStatus.
inline constexpr std::uintptr_t GetLoadingStatus = 0x005FC020;
inline constexpr std::uintptr_t FindGameplayElement = 0x005FA6D0;
inline constexpr std::uintptr_t ConstraintVtable = 0x00BFE908; // RTTI: GMissionConstraint, primary.
inline constexpr std::uintptr_t TimerListenerVtable = 0x00BFDC5C; // RTTI: GTimerListener.
// 6416F0 computes the stock event payout and passes it to 5FEC30, which applies the
// earnings boost, the career balance and the result-screen value. 641A8B is its only caller.
inline constexpr std::uintptr_t AwardEventCash = 0x005FEC30;
inline constexpr std::uintptr_t AwardEventCashCall = 0x00641A8B;
inline constexpr std::uintptr_t FinishRaceTypeRegistrationCall = 0x0065C250;
inline constexpr std::uintptr_t LuaPushString = 0x00A240E0;
inline constexpr std::uintptr_t LuaPushNumber = 0x00A24080; // This build uses float32 lua_Number.
inline constexpr std::uintptr_t LuaSetTable = 0x00A24460;
inline constexpr std::uintptr_t LuaSetTop = 0x00A23CC0;
}
namespace layout
{
inline constexpr unsigned StatusParameters = 4; // Primary IMissionStatus virtual byte slot.
inline constexpr unsigned ParametersKey = 8;
inline constexpr unsigned StartPosition = 0x54; // GMissionParameters, out Vector3*, RET 4.
inline constexpr unsigned StartForward = 0x58;
inline constexpr unsigned GameStatusLoadingInterface = 0x14;
inline constexpr unsigned ConstraintListener = 0x2C;
inline constexpr unsigned TimerLimit = 0x0C;
inline constexpr unsigned TimerElapsed = 0x10;
}
inline constexpr unsigned ConstraintElementType = 6;
inline constexpr unsigned GameplayClass = 0x5CEA9D46;
inline constexpr unsigned EventTypeAttribute = 0x6A8B0E4F;
inline constexpr int LuaTableBelowKeyValue = -3;
inline constexpr unsigned MessageFlags = 4;
inline constexpr std::array<unsigned char, 13> PlacementSignature = {
    0x57, 0x8B, 0x7C, 0x24, 0x08, 0x6A, 0x01, 0x57, 0xE8, 0x33, 0xE3, 0xFF, 0xFF};
inline constexpr std::array<unsigned char, 8> FindGameplayElementSignature = {0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14, 0x8B};
inline constexpr std::array<unsigned char, 8> InitializeSignature = {0x8B, 0x44, 0x24, 0x04, 0x56, 0x8B, 0xF1, 0x57};
inline constexpr std::array<unsigned char, 8> SendSignature = {0x53, 0x8B, 0x5C, 0x24, 0x0C, 0x55, 0x8B, 0x6C};
inline constexpr std::array<unsigned char, 8> LoadingStatusSignature = {0x56, 0x33, 0xF6, 0x80, 0x79, 0x60, 0x00, 0x75};
inline constexpr std::array<unsigned char, 7> AwardEventCashSignature = {0x6A, 0xFF, 0x68, 0xA8, 0x26, 0xBA, 0x00};
inline constexpr std::array<unsigned char, 8> LuaPushNumberSignature = {0x8B, 0x44, 0x24, 0x04, 0xD9, 0x44, 0x24, 0x08};
inline constexpr std::array<unsigned char, 7> LuaPushStringSignature = {0x55, 0x8B, 0x6C, 0x24, 0x0C, 0x85, 0xED};
inline constexpr std::array<unsigned char, 9> LuaSetTableSignature = {0x8B, 0x4C, 0x24, 0x08, 0x56, 0x8B, 0x74, 0x24, 0x08};
inline constexpr std::array<unsigned char, 10> LuaSetTopSignature = {0x8B, 0x4C, 0x24, 0x08, 0x85, 0xC9, 0x8B, 0x44, 0x24, 0x04};
inline constexpr std::array<unsigned char, 8> LoadGameplaySignature = {0x6A, 0xFF, 0x68, 0x18, 0x59, 0xBA, 0x00, 0x64};
inline constexpr std::array<unsigned char, 8> StartEventSignature = {0x53, 0x55, 0x56, 0x57, 0x8B, 0xD9, 0xE9, 0x4A};
inline constexpr std::array<unsigned char, 8> FindEventSignature = {0x55, 0x57, 0x8B, 0xF9, 0x33, 0xC0, 0x33, 0xED};
inline constexpr std::array<unsigned char, 8> RequestResourceSignature = {0x8B, 0x44, 0x24, 0x20, 0x8B, 0x4C, 0x24, 0x1C};
inline constexpr std::array<unsigned char, 8> ResourceCompleteSignature = {0x83, 0x79, 0x38, 0x00, 0x74, 0x0C, 0x83, 0x79};
}
