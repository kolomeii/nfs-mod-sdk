#pragma once
#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::music
{
// Sound::MusicLogic. Playback copies the pursuit context at 4A38C7,
// then calls Logic->Tick through slot 0x0C at 4A3B0C.
inline constexpr std::uintptr_t LogicVtable = 0x00BE2A8C;
inline constexpr std::uintptr_t PlaybackVtable = 0x00BE28A8;
inline constexpr std::uintptr_t TickSlot = 0x00BE2A98;
inline constexpr std::uintptr_t Tick = 0x00497730;
inline constexpr std::uintptr_t Dispatch = 0x00497720;
inline constexpr std::uintptr_t ChangeState = 0x00497760;
inline constexpr std::uintptr_t Terminal = 0x0047FF80;
inline constexpr std::uintptr_t TerminalComplete = 0x0048002E;
inline constexpr std::uintptr_t Ready = 0x004AE010;
inline constexpr std::uintptr_t ChaseTerminate = 0x004760C0;
inline constexpr std::uintptr_t PostChase = 0x00493630;
inline constexpr std::uintptr_t PlaybackFlags = 0x00D83DE8;
inline constexpr std::array<std::uintptr_t, 15> PursuitStates = {
    0x00496CA0, 0x00493320, 0x00491100, 0x0048DEF0, 0x004877E0, 0x00480190, 0x00492B70,
    0x00490E00, 0x00492EE0, 0x00493170, 0x0048DD50, 0x00487640, 0x004947F0, ChaseTerminate, PostChase};
}
