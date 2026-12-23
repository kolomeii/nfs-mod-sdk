#pragma once
#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::patrol_audio
{
// CSTATEMGR_Siren::Update, roster and object handle lookup at 496002..49606D.
inline constexpr std::uintptr_t UpdateSlot = 0x00BE0494;
inline constexpr std::uintptr_t Update = 0x00495F80;
inline constexpr std::uintptr_t Cars = 0x00D2778C;
inline constexpr std::uintptr_t CarCount = 0x00D27794;
inline constexpr std::uintptr_t Handles = 0x00D4407C;
inline constexpr std::uintptr_t HandleCount = 0x00D44084;
inline constexpr std::array<unsigned char, 7> UpdatePrefix = {0x6A,0xFF,0x68,0xEB,0x5E,0xB9,0x00};
// SFXOBJ_Siren::UpdateParameters. FX_Siren sends two Q15 levels to
// AEMS voice controls 8 and 5. The packet starts after the event pointer.
inline constexpr std::uintptr_t SirenVtable = 0x00BE12A8;
inline constexpr unsigned MixSlot = 0x28;
inline constexpr std::uintptr_t MixSiren = 0x0047E720;
inline constexpr std::array<unsigned char, 12> MixPrefix = {
    0x83,0xEC,0x14,0x53,0x57,0x8B,0xF9,0x33,0xDB,0x39,0x5F,0x34};
inline constexpr std::uintptr_t ReadSirenCar = 0x0047E808;
inline constexpr std::array<unsigned char, 9> ReadSirenCarCode = {
    0x8B,0x47,0x30,0x8B,0x48,0x18,0x8B,0x71,0x34};
inline constexpr unsigned SirenController = 0x30;
inline constexpr unsigned ControllerState = 0x18;
inline constexpr unsigned StateCar = 0x34;
inline constexpr unsigned SirenEvent = 0x34;
inline constexpr unsigned FirstLevel = 1;
inline constexpr unsigned SecondLevel = 2;
inline constexpr unsigned MaxLevel = 0x7FFF;
inline constexpr std::uintptr_t WriteSirenLevels = 0x0047E93E;
inline constexpr std::array<unsigned char, 32> WriteSirenLevelsCode = {
    0x89,0x56,0x08,0x8B,0x77,0x34,0x8B,0xD5,0x7D,0x04,0x33,0xD2,0xEB,0x0D,0x81,0xFD,
    0xFF,0x7F,0x00,0x00,0x7E,0x05,0xBA,0xFF,0x7F,0x00,0x00,0x85,0xDB,0x89,0x56,0x0C};
inline constexpr std::uintptr_t ReadSirenEvent = 0x0047EA79;
inline constexpr std::array<unsigned char, 13> ReadSirenEventCode = {
    0x8B,0x7F,0x34,0x8B,0x0F,0x85,0xC9,0x74,0x09,0x83,0xC7,0x04,0x57};
inline constexpr std::uintptr_t SubmitSirenCall = 0x0047EA86;
inline constexpr std::uintptr_t Submit = 0x009A64F0;
inline constexpr std::array<unsigned char, 7> SubmitPrefix = {0xA1,0x7C,0x7C,0x35,0x01,0x56,0x6A};

// SoundAI primary selection, participant selection and pursuit context.
inline constexpr std::uintptr_t IsPlayerPursuit = 0x00417E10;
// SoundAI service. UpdateParticipants rebuilds bit 11 at SoundAI+4C.
inline constexpr std::uintptr_t UpdateContextCall = 0x007E2D3A;
inline constexpr std::uintptr_t UpdateContext = 0x007DFF00;
inline constexpr std::uintptr_t UpdateParticipantsCall = 0x007E2D41;
inline constexpr std::uintptr_t UpdateParticipants = 0x007E0A00;
inline constexpr std::uintptr_t UpdateTelemetryCall = 0x007E2D48;
inline constexpr std::uintptr_t UpdateTelemetry = 0x007DC140;
inline constexpr std::uintptr_t SetMultipleSuspects = 0x007E0BB4;
inline constexpr std::uintptr_t InitPursuitGrammar = 0x007D9860;
inline constexpr std::array<unsigned char, 7> MultipleSuspectsPrefix = {0x81, 0x4E, 0x4C, 0, 8, 0, 0};
inline constexpr std::array<unsigned char, 8> PredicatePrefix = {0x8B,0x81,0xCC,0x00,0x00,0x00,0x85,0xC0};
inline constexpr std::array<std::uintptr_t, 6> SelectionCalls = {
    0x007CB164, 0x007CB1A3, 0x007CB1C8, 0x007CB215, 0x007DFF35, 0x007DFF48};
}
