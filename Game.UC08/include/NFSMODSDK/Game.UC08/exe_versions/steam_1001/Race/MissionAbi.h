#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::mission
{
inline constexpr std::uintptr_t CurrentHub = 0x00D9B974;
inline constexpr std::uintptr_t CareerHubVtable = 0x00BFECEC;
inline constexpr std::uintptr_t StartEventFromKey = 0x00633820;
inline constexpr std::uintptr_t EventDatabase = 0x00D9B924;
inline constexpr std::uintptr_t FindEventParameters = 0x005FD780;
inline constexpr std::uintptr_t PlaceLocalPlayer = 0x007C2940;
inline constexpr std::uintptr_t PlacementStreamingContext = 0x01278FFC;
inline constexpr std::uintptr_t GetStartPosition = 0x0063B180;
inline constexpr std::uintptr_t GetStartForward = 0x0063B2A0;
inline constexpr std::uintptr_t Status = 0x00DE6DCC;
inline constexpr std::uintptr_t StatusVtable = 0x00BFEBE4;
inline constexpr std::uintptr_t ParametersVtable = 0x00BFD724;
inline constexpr std::uintptr_t InitializeStatusSlot = 0x00BFEBB4; // Secondary +4, virtual byte slot +8.
inline constexpr std::uintptr_t InitializeStatus = 0x00639200;
inline constexpr std::uintptr_t SendScriptMessage = 0x00600EC0;
inline constexpr std::uintptr_t GameStatus = 0x00DE6DC4;
inline constexpr std::uintptr_t GameStatusVtable = 0x00BFE7AC;
inline constexpr std::uintptr_t GetLoadingStatus = 0x005FC100;
inline constexpr std::uintptr_t FindGameplayElement = 0x005FA7C0;
inline constexpr std::uintptr_t ConstraintVtable = 0x00BFD8E8;
inline constexpr std::uintptr_t TimerListenerVtable = 0x00BFCC3C;
inline constexpr std::uintptr_t AwardEventCash = 0x005FED00;
inline constexpr std::uintptr_t AwardEventCashCall = 0x00641AAB;
inline constexpr std::uintptr_t FindAttribCollection = 0x00464A20;
inline constexpr std::uintptr_t ConstructAttribInstance = 0x00462C80;

inline constexpr std::array<unsigned char, 8> InitializePrefix = {0x8B, 0x44, 0x24, 0x04, 0x56, 0x8B, 0xF1, 0x57};
inline constexpr std::array<unsigned char, 8> SendPrefix = {0x53, 0x8B, 0x5C, 0x24, 0x0C, 0x55, 0x8B, 0x6C};
inline constexpr std::array<unsigned char, 8> LoadingPrefix = {0x56, 0x33, 0xF6, 0x80, 0x79, 0x60, 0x00, 0x75};
inline constexpr std::array<unsigned char, 13> PlacementPrefix = {
    0x57, 0x8B, 0x7C, 0x24, 0x08, 0x6A, 0x01, 0x57, 0xE8, 0x23, 0xE3, 0xFF, 0xFF};
inline constexpr std::array<unsigned char, 8> FindElementPrefix = {0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14, 0x8B};
inline constexpr std::array<unsigned char, 10> StartEventPrefix = {0x53, 0x55, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14, 0x8B, 0xD9};
inline constexpr std::array<unsigned char, 8> FindParametersPrefix = {0x55, 0x57, 0x8B, 0xF9, 0x33, 0xC0, 0x33, 0xED};
inline constexpr std::array<unsigned char, 7> AwardCashPrefix = {0x6A, 0xFF, 0x68, 0x88, 0x25, 0xBA, 0x00};
}
