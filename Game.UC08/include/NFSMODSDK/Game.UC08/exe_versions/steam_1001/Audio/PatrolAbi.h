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
