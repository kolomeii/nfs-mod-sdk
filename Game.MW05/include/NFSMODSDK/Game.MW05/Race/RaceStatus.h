#pragma once

#include <NFSMODSDK/Game.MW05/Race/RaceStatusEnums.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Race/RaceParameters.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class GRacerInfo final
{
public:
    using NativeType = native::GRacerInfo;
    GRacerInfo();
    GRacerInfo(native::GRaceStatus* pRaceStatus, int nIndex);

    bool IsValid() const;
    NativeType* GetNativeObject() const;
    int GetIndex() const;
    native::ISimable* GetSimable() const;

    bool IsKnockedOut() const;
    bool IsTotalled() const;
    bool IsEngineBlown() const;
    bool IsBusted() const;
    bool IsChallengeComplete() const;
    bool IsFinished() const;
    bool DidNotFinish() const;
    bool IsDisabled() const;
    bool IsEliminated() const;
    bool IsAvailablePursuitTarget() const;
    bool PublishBustedDidNotFinish() const;
    bool PublishFinished() const;
    bool PublishDidNotFinish() const;
    int GetRanking() const;
    // Local field update matching both ranking columns used by UpdateRanks.
    // Does not run native ranking calculation or finish/reward processing.
    bool SetRanking(int ranking) const;

private:
    bool ReadFlag(std::size_t nOffset) const;
    bool WriteFlag(std::size_t nOffset, bool bValue) const;

    native::GRaceStatus* m_pRaceStatus = nullptr;
    int m_nIndex = -1;
};

// Non-owning view over the global GRaceStatus singleton. All recovered offsets
// and the racer-handle/index distinction are contained in this class.
class GRaceStatus final
{
public:
    using NativeType = native::GRaceStatus;
    static constexpr int MaximumRacers = 16;
    GRaceStatus();
    explicit GRaceStatus(NativeType* pNativeStatus);

    static GRaceStatus Get();

    bool IsValid() const;
    NativeType* GetNativeObject() const;
    bool IsLoading() const;
    ERacePlayMode GetPlayMode() const;
    RaceContext GetContext() const;
    bool IsActivelyRacing() const;
    bool IsFreeroam() const;
    bool IsRacing() const;
    bool IsRaceTimerRunning() const;
    bool IsDrivingSessionActive() const;
    bool SetActivelyRacing(bool bActive) const;

    native::GRaceParameters* GetParameters() const;
    int GetRaceType() const;
    // Native Blacklist number (15 Sonny .. 1 Razor), zero for other events.
    int GetBlacklistOpponentBin() const;
    bool IsFinalBossRace() const;
    // Native unpause/abandon-message sequence; preserves rival-series records.
    bool CanNotifyRaceAbandoned() const;
    bool NotifyRaceAbandoned() const;
    float GetMaximumHeatLevel() const;
    std::uint32_t GetCareerCashReward() const;
    int GetRacerCount() const;
    // false when the current race has no parameters; no native call is made.
    bool UpdateRanks() const;
    bool ShowRaceOverMessage() const;
    bool ShowPostRaceResults() const;
    bool ShowWinningPostRaceScreen() const;
    GRacerInfo GetRacer(int nIndex) const;
    GRacerInfo FindRacer(native::ISimable* pSimable) const;
    bool ContainsRacer(native::ISimable* pSimable) const;

private:
    NativeType* m_pNativeStatus = nullptr;
};
} // namespace NFSMODSDK::MW05
