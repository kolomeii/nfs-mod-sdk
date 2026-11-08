#pragma once

#include <cstdint>

namespace NFSMODSDK::UC08
{
// GRace::Type values registered by 65BF10 in the supported EXE.
// This is an identifier, never an array index or an IEventParameters kind.
enum class RaceType : std::int32_t
{
    None = -1,
    P2P = 0,
    Circuit = 1,
    Checkpoint = 2,
    CopsAndRobbers = 3,
    OutRun = 4,
    HighWayBattle = 5,
    Challenge = 6,
    ChallengeBounty = 7,
    ChallengeCopTakeout = 8,
    ChallengeEscape = 9,
    Mission = 10,
    Shop = 11,
    NotSupported = 12,
    NumTypes = 13, // Native sentinel: do not enlarge native tables with this value.
    Interceptor = 64
};
static_assert(static_cast<int>(RaceType::Interceptor) > static_cast<int>(RaceType::NumTypes));
static_assert(static_cast<int>(RaceType::Interceptor) <= INT8_MAX); // GRaceParameters caches a signed byte.
}
