#pragma once

#include <NFSMODSDK/Game.UC08/exe_versions/securom_1001/Audio/PoliceMusicAbi.h>

namespace NFSMODSDK::UC08::police_music
{
// Playback's copy of SoundAI's pursuit context. The two profiles share the
// ordering of PursuitStates. Normal/Low/High accept 13, Outrun accepts 11.
inline constexpr unsigned ActivePursuitContext = 0;
inline constexpr unsigned SearchPursuitContext = 1;
inline constexpr unsigned NormalIndex = 6;
inline constexpr unsigned HighIndex = 8;
inline constexpr unsigned OutrunIndex = 9;
inline constexpr int LostSight = 13;
inline constexpr int RegainedSight = 11;
}
