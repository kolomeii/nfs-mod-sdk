#pragma once

#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05::native
{
struct GRacerInfo
{
    std::uint32_t mSimableHandle;
    int mRankParticipant; // UpdateRanks publishes a rank only when this is nonzero.
    std::uint8_t m_unknown8[0x8];
    int mRanking;
    int mPublishedRanking;
    float mPercentComplete;
    std::uint8_t mKnockedOut;
    std::uint8_t mTotalled;
    std::uint8_t mEngineBlown;
    std::uint8_t mBusted;
    std::uint8_t mChallengeComplete;
    std::uint8_t mFinished;
    std::uint8_t m_unknown22[0x16E];
    std::uint8_t mDidNotFinish;
    std::uint8_t m_unknown191[0x3];
};

static_assert(sizeof(GRacerInfo) == 0x194);
static_assert(offsetof(GRacerInfo, mRanking) == 0x10);
static_assert(offsetof(GRacerInfo, mKnockedOut) == 0x1C);
static_assert(offsetof(GRacerInfo, mFinished) == 0x21);
static_assert(offsetof(GRacerInfo, mDidNotFinish) == 0x190);

// Partial layout: the game owns these objects, so never allocate or copy one.
struct GRaceStatus
{
    std::uint8_t m_unknown0[0x18];
    GRacerInfo mRaceInfo[16];
    int mRacerCount;
    std::uint8_t mIsLoading;
    std::uint8_t m_unknown195D[0x3];
    int mPlayMode; // 0 is free roam, 1 is racing.
    int mRaceContext;
    GRaceParameters* mRaceParameters;
    std::uint8_t m_unknown196C[0xC];
    std::uint8_t mRaceTimerRunning;
    std::uint8_t m_unknown1979[0x11];
    std::uint8_t mActivelyRacing;
};

static_assert(offsetof(GRaceStatus, mRaceInfo) == 0x18);
static_assert(offsetof(GRaceStatus, mRacerCount) == 0x1958);
static_assert(offsetof(GRaceStatus, mIsLoading) == 0x195C);
static_assert(offsetof(GRaceStatus, mPlayMode) == 0x1960);
static_assert(offsetof(GRaceStatus, mRaceContext) == 0x1964);
static_assert(offsetof(GRaceStatus, mRaceParameters) == 0x1968);
static_assert(offsetof(GRaceStatus, mRaceTimerRunning) == 0x1978);
static_assert(offsetof(GRaceStatus, mActivelyRacing) == 0x198A);
} // namespace NFSMODSDK::MW05::native
