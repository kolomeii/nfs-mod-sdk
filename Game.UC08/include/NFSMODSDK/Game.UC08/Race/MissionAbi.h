#pragma once

#include <array>
#include <cstddef>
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
inline constexpr unsigned GameStatusLoadingInterface = 0x14;
inline constexpr unsigned ConstraintListener = 0x2C;
inline constexpr unsigned TimerLimit = 0x0C;
inline constexpr unsigned TimerElapsed = 0x10;
}
inline constexpr unsigned ConstraintElementType = 6;
inline constexpr unsigned GameplayClass = 0x5CEA9D46;
inline constexpr unsigned EventTypeAttribute = 0x6A8B0E4F;
inline constexpr char InterceptorTypeName[] = "Interceptor"; // GRaceType.Interceptor in Lua.
inline constexpr int LuaTableBelowKeyValue = -3;
inline constexpr unsigned InterceptorTimerKey = 0xE91162E6; // race_bin_career/P001/interceptor_chase/time_limit
// SCRIPTS\PoliceCareerGameplay_<variant name>.BIN; tools/install_mod.py uses the same names.
// The native reader replaces .BIN with .LZC before reading/decompressing the VPAK.
inline constexpr char GameplayPathPrefix[] = "SCRIPTS\\PoliceCareerGameplay_";
inline constexpr char EventsPath[] = "SCRIPTS\\PoliceCareerEvents.bun";
inline constexpr char UiPath[] = "SCRIPTS\\PoliceCareerUi.bun";
namespace label
{
// Native bStringHash labels, distinct from Attrib collection/event hashes.
inline constexpr unsigned EventName = 0x4883BFBF; // Event_Name_E901
inline constexpr unsigned EventNameDetails = 0x86C9B98D; // Event_Name_E901_LC
inline constexpr unsigned Time = 0xA449E3CD; // Mission_Time_E901
inline constexpr unsigned Location = 0xB83AA017; // Mission_Location_E901
inline constexpr unsigned Description = 0xF50A265D; // MISSION_DESC_E901
inline constexpr unsigned Objective = 0xA0DB4A79; // MISSION_OBJ_E901
inline constexpr unsigned Victory = 0xFCC63712; // MISSION_MSG_WIN_E901
inline constexpr unsigned Defeat = 0x63D982F7; // MISSION_MSG_LOSE_E901
// 5551D0 maps stock event IDs to result suffixes; unknown E901 yields "".
// These aliases must only be supplied while our native mission owns the result.
inline constexpr unsigned UnmappedVictory = 0xDE005693; // MISSION_MSG_WIN_
inline constexpr unsigned UnmappedDefeat = 0x9D4777F8; // MISSION_MSG_LOSE_
}
inline constexpr unsigned MessageFlags = 4;
inline constexpr unsigned InterceptorKey = 0xDBC60AAC; // Attrib key: race_bin_career/P001.
inline constexpr unsigned InterceptorEventId = 0x2FC2D44F; // Attrib hash: E901; stock map requires E-prefixed IDs.
inline constexpr char InterceptorEventCode[] = "E901";
// Attrib key: pc_interceptor_type in gpcore. Unlike race_bin_career rows, it stays resident in free roam.
inline constexpr unsigned InterceptorTypeKey = 0x6FD87B03;
inline constexpr unsigned InterceptorPreset = 0xA405C11A; // racer_079, stock compatible presetride.
inline constexpr char WonMessage[] = "PC_InterceptorWon";
inline constexpr char LostMessage[] = "PC_InterceptorLost";
inline constexpr char CancelMessage[] = "PC_InterceptorCancel";
inline constexpr char TimedOutMessage[] = "PC_InterceptorTimedOut";
inline constexpr std::array<unsigned char, 8> FindGameplayElementSignature = {0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14, 0x8B};
inline constexpr std::array<unsigned char, 8> InitializeSignature = {0x8B, 0x44, 0x24, 0x04, 0x56, 0x8B, 0xF1, 0x57};
inline constexpr std::array<unsigned char, 8> SendSignature = {0x53, 0x8B, 0x5C, 0x24, 0x0C, 0x55, 0x8B, 0x6C};
inline constexpr std::array<unsigned char, 8> LoadingStatusSignature = {0x56, 0x33, 0xF6, 0x80, 0x79, 0x60, 0x00, 0x75};
inline constexpr std::array<unsigned char, 7> AwardEventCashSignature = {0x6A, 0xFF, 0x68, 0xA8, 0x26, 0xBA, 0x00};
inline constexpr std::array<unsigned char, 8> LuaPushNumberSignature = {0x8B, 0x44, 0x24, 0x04, 0xD9, 0x44, 0x24, 0x08};
inline constexpr std::array<unsigned char, 7> LuaPushStringSignature = {0x55, 0x8B, 0x6C, 0x24, 0x0C, 0x85, 0xED};
inline constexpr std::array<unsigned char, 9> LuaSetTableSignature = {0x8B, 0x4C, 0x24, 0x08, 0x56, 0x8B, 0x74, 0x24, 0x08};
inline constexpr std::array<unsigned char, 10> LuaSetTopSignature = {0x8B, 0x4C, 0x24, 0x08, 0x85, 0xC9, 0x8B, 0x44, 0x24, 0x04};
// The same nfs.exe ships with differently laid out GLOBAL/gameplay.bin files. Each source the
// asset writer accepts derives its own SCRIPTS gameplay file, named by the variant; a package
// may carry every variant, and only the one derived from the installed source is mounted.
struct GameplayVariant
{
    const char* name;
    std::array<unsigned char, 32> sourceSha256; // GLOBAL/gameplay.bin
    std::array<unsigned char, 32> gameplaySha256;
    std::array<unsigned char, 32> gameplayLzcSha256;
};
inline constexpr std::array<GameplayVariant, 2> GameplayVariants = {{
    {"non-steam",
     {0xDF, 0xC3, 0xD6, 0x2E, 0xA5, 0xD3, 0x12, 0xB9, 0x27, 0x40, 0x04, 0x12, 0x32, 0xD7, 0xDF, 0xB7,
      0xC7, 0x19, 0xCA, 0x32, 0x68, 0x25, 0x31, 0x52, 0xE9, 0x0C, 0xED, 0x88, 0x3F, 0x3D, 0x2F, 0x5E},
     {0xA3, 0x38, 0x0F, 0xD6, 0x81, 0xAE, 0x4E, 0xEA, 0xE2, 0xC4, 0x17, 0xB0, 0x2F, 0x3C, 0xAA, 0x5C,
      0x13, 0x67, 0x5A, 0x37, 0x7B, 0x21, 0xE7, 0x23, 0xCD, 0xD2, 0xD5, 0xA2, 0x85, 0xD5, 0xD8, 0xB2},
     {0x07, 0x1D, 0x0A, 0xCB, 0xBA, 0x11, 0xC6, 0xDC, 0x94, 0xB1, 0x60, 0xCE, 0x11, 0x4F, 0xF4, 0x1E,
      0x69, 0xB4, 0x4C, 0x52, 0x4A, 0x58, 0x2C, 0x2C, 0x48, 0xFB, 0x64, 0xE8, 0x02, 0xEA, 0xFC, 0xB1}},
    {"steam",
     {0x18, 0x4B, 0xA4, 0x1F, 0x2E, 0xB1, 0x6C, 0x45, 0xE4, 0x34, 0xCF, 0xED, 0xB1, 0x69, 0xAD, 0x3A,
      0xCF, 0x4F, 0x69, 0x24, 0x3F, 0x43, 0xFE, 0xD6, 0x42, 0x17, 0x8E, 0xE2, 0x91, 0xCF, 0x70, 0xC2},
     {0x02, 0xB3, 0xBE, 0x2F, 0x85, 0x63, 0xE6, 0x6B, 0x42, 0x01, 0xFE, 0x94, 0x1B, 0x0D, 0x27, 0x64,
      0xE9, 0x4A, 0x9F, 0x53, 0xB2, 0x7C, 0xFE, 0x0D, 0xA0, 0xB0, 0xB8, 0x55, 0x03, 0x2A, 0xF7, 0xFB},
     {0x01, 0xE2, 0xA5, 0xC7, 0x04, 0xD9, 0xBC, 0xFC, 0x01, 0x48, 0x71, 0x39, 0x27, 0xB3, 0x20, 0xA4,
      0xD8, 0x15, 0x2E, 0x96, 0x8A, 0xF7, 0x1E, 0x74, 0x1C, 0xC0, 0x04, 0x11, 0x04, 0xA8, 0x5C, 0x81}},
}};
inline constexpr std::array<unsigned char, 32> EventsSha256 = {
    0x00, 0x08, 0xAC, 0x5E, 0xF3, 0x66, 0xD5, 0x02, 0xD6, 0xE9, 0xEF, 0xA6, 0x74, 0xCC, 0xF3, 0x3B,
    0x11, 0x20, 0xE6, 0x3C, 0xE9, 0x76, 0x0B, 0x11, 0x66, 0x47, 0x0B, 0xA9, 0xFD, 0x3F, 0xE8, 0x12};
inline constexpr std::array<unsigned char, 32> UiSha256 = {
    0xD5, 0x21, 0x78, 0x2B, 0xB7, 0x49, 0x6D, 0xBA, 0xAA, 0x72, 0xD3, 0x83, 0x83, 0xA6, 0x71, 0x8B,
    0xA1, 0xB4, 0xAB, 0xD3, 0xBE, 0xF6, 0x53, 0xE2, 0x61, 0x57, 0xAC, 0x8F, 0x3F, 0xC4, 0xE5, 0xFC};
inline constexpr std::array<unsigned char, 32> WorldMapSha256 = {
    0x09, 0x6F, 0x73, 0xDC, 0x1F, 0x86, 0xB1, 0x35, 0x85, 0x45, 0x8B, 0xAF, 0x6C, 0x4F, 0xD5, 0x4A,
    0x73, 0xC3, 0x24, 0xB3, 0xC8, 0xF9, 0x6B, 0xD9, 0x03, 0x06, 0x09, 0xB4, 0x3A, 0x52, 0x9F, 0xE0};
inline constexpr std::array<unsigned char, 32> DistrictMapSha256 = {
    0xE9, 0xD4, 0xA2, 0xEE, 0x2A, 0x78, 0x16, 0xAB, 0xC4, 0xAB, 0xCE, 0x1C, 0x6E, 0xE7, 0x1F, 0x08,
    0x33, 0x07, 0x6B, 0x3A, 0x44, 0x70, 0xBE, 0x61, 0xBB, 0x8C, 0xE6, 0xA4, 0x6B, 0xE1, 0x73, 0x80};
inline constexpr std::array<unsigned char, 8> LoadGameplaySignature = {0x6A, 0xFF, 0x68, 0x18, 0x59, 0xBA, 0x00, 0x64};
inline constexpr std::array<unsigned char, 8> StartEventSignature = {0x53, 0x55, 0x56, 0x57, 0x8B, 0xD9, 0xE9, 0x4A};
// GHub::StartEventFromKey prologue before its relative jmp: push ebx/ebp/esi/edi, mov ebx,ecx.
// Whole instructions without relative operands; also the entry the Lua binding GHub.StartEventFromKey calls.
inline constexpr std::size_t StartEventPrologueSize = 6;
inline constexpr std::array<unsigned char, 8> FindEventSignature = {0x55, 0x57, 0x8B, 0xF9, 0x33, 0xC0, 0x33, 0xED};
inline constexpr std::array<unsigned char, 8> RequestResourceSignature = {0x8B, 0x44, 0x24, 0x20, 0x8B, 0x4C, 0x24, 0x1C};
inline constexpr std::array<unsigned char, 8> ResourceCompleteSignature = {0x83, 0x79, 0x38, 0x00, 0x74, 0x0C, 0x83, 0x79};
}
