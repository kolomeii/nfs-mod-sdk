#include <NFSMODSDK/Game.MW05/Race/RaceStatus.h>
#include <NFSMODSDK/Game.MW05/Career/RaceBin.h>
#include <NFSMODSDK/Game.MW05/Career/CareerRaceAbi.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Constants.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
using CareerRaceProfile = MW05::abi::CareerRace;

namespace
{
constexpr int MAX_RACERS = GRaceStatus::MaximumRacers;

using TGetGameElement = native::ISimable*(NFSMOD_CDECL*)(int);
using TShowRaceOverMessage = void(NFSMOD_CDECL*)();
using TAllocateEvent = void*(NFSMOD_CDECL*)(std::size_t);
using TConstructShowResultsEvent = void*(NFSMOD_THISCALL*)(void*, int, bool);
using TSetActivelyRacing = void(NFSMOD_THISCALL*)(native::GRaceStatus*, bool);

native::ISimable* GetRacerSimable(int nIndex)
{
    if (nIndex < 0 || nIndex >= MAX_RACERS)
    {
        return nullptr;
    }
    const auto getRacer = reinterpret_cast<TGetGameElement>(GameMemory::Rebase(
        MW05::address::function::GetRacerGameElement
    ));
    return getRacer ? getRacer(nIndex + 1) : nullptr;
}
} // namespace

GRacerInfo::GRacerInfo() = default;

GRacerInfo::GRacerInfo(native::GRaceStatus* pRaceStatus, int nIndex) :
    m_pRaceStatus(pRaceStatus),
    m_nIndex(nIndex)
{
}

bool GRacerInfo::IsValid() const
{
    return GetNativeObject() != nullptr;
}

GRacerInfo::NativeType* GRacerInfo::GetNativeObject() const
{
    if (!m_pRaceStatus || m_nIndex < 0 || m_nIndex >= MAX_RACERS)
    {
        return nullptr;
    }
    auto* record = reinterpret_cast<std::uint8_t*>(m_pRaceStatus) + MW05::layout::RaceInfo + m_nIndex *
                   MW05::layout::RaceInfoStride;
    return GameMemory::IsReadable(record, MW05::layout::RaceInfoStride)
               ? reinterpret_cast<NativeType*>(record)
               : nullptr;
}

int GRacerInfo::GetIndex() const
{
    return IsValid() ? m_nIndex : -1;
}

native::ISimable* GRacerInfo::GetSimable() const
{
    return IsValid() ? GetRacerSimable(m_nIndex) : nullptr;
}

bool GRacerInfo::IsKnockedOut() const
{
    return ReadFlag(MW05::layout::RacerKnockedOut);
}

bool GRacerInfo::IsTotalled() const
{
    return ReadFlag(MW05::layout::RacerTotalled);
}

bool GRacerInfo::IsEngineBlown() const
{
    return ReadFlag(MW05::layout::RacerEngineBlown);
}

bool GRacerInfo::IsBusted() const
{
    return ReadFlag(MW05::layout::RacerBusted);
}

bool GRacerInfo::IsChallengeComplete() const
{
    return ReadFlag(MW05::layout::RacerChallengeComplete);
}

bool GRacerInfo::IsFinished() const
{
    return ReadFlag(MW05::layout::RacerFinished);
}

bool GRacerInfo::DidNotFinish() const
{
    return ReadFlag(MW05::layout::RacerDidNotFinish);
}

bool GRacerInfo::IsDisabled() const
{
    return IsKnockedOut() || IsTotalled() || IsEngineBlown();
}

bool GRacerInfo::IsEliminated() const
{
    return IsDisabled() || IsBusted() || IsChallengeComplete() || IsFinished() || DidNotFinish();
}

bool GRacerInfo::IsAvailablePursuitTarget() const
{
    return IsValid() && GetSimable() != nullptr && !IsEliminated();
}

bool GRacerInfo::PublishBustedDidNotFinish() const
{
    // CommitRacerBust owns the vehicle/AI transition. GRaceStatus keeps a
    // separate result record which must be updated for the post-race script,
    // but calling Game_NotifyRaceFinished with the arrested Simable re-enters
    // finish-line code that assumes a live racer and corrupts its async UI
    // work item. Publish only the two result flags consumed by standings.
    return WriteFlag(MW05::layout::RacerBusted, true) && WriteFlag(MW05::layout::RacerDidNotFinish, true);
}

bool GRacerInfo::PublishFinished() const
{
    return WriteFlag(MW05::layout::RacerFinished, true) && WriteFlag(MW05::layout::RacerDidNotFinish, false);
}

bool GRacerInfo::PublishDidNotFinish() const
{
    return WriteFlag(MW05::layout::RacerFinished, false) && WriteFlag(MW05::layout::RacerDidNotFinish, true);
}

int GRacerInfo::GetRanking() const
{
    const auto* record = GetNativeObject();
    return record ? MW05::GetField<int>(record, MW05::layout::RacerRanking) : 0;
}

bool GRacerInfo::SetRanking(int ranking) const
{
    auto* record = GetNativeObject();
    if (!record || ranking < 1 || ranking > MAX_RACERS)
    {
        return false;
    }
    MW05::GetField<int>(record, MW05::layout::RacerRanking) = ranking;
    // UpdateRanks writes +0x14 only for a ranked participant (+0x04).
    MW05::GetField<int>(record, MW05::layout::RacerPublishedRanking) = MW05::GetField<int>(
                                                                        record,
                                                                        MW05::layout::RacerRankParticipant
                                                                    )
                                                                        ? ranking
                                                                        : 0;
    return true;
}

bool GRacerInfo::ReadFlag(std::size_t nOffset) const
{
    const auto* record = GetNativeObject();
    return record && nOffset < MW05::layout::RaceInfoStride && MW05::GetField<std::uint8_t>(record, nOffset) != 0;
}

bool GRacerInfo::WriteFlag(std::size_t nOffset, bool bValue) const
{
    auto* record = GetNativeObject();
    if (!record || nOffset >= MW05::layout::RaceInfoStride)
    {
        return false;
    }
    MW05::GetField<std::uint8_t>(record, nOffset) = bValue ? 1u : 0u;
    return true;
}

GRaceStatus::GRaceStatus() = default;

GRaceStatus::GRaceStatus(NativeType* pNativeStatus) :
    m_pNativeStatus(pNativeStatus)
{
}

GRaceStatus GRaceStatus::Get()
{
    auto** ppStatus = reinterpret_cast<native::GRaceStatus**>(GameMemory::Rebase(MW05::address::global::RaceStatus));
    return GameMemory::IsReadable(ppStatus) ? GRaceStatus(*ppStatus) : GRaceStatus();
}

bool GRaceStatus::IsValid() const
{
    return GameMemory::IsReadable(m_pNativeStatus, MW05::layout::RaceActivelyRacing + 1);
}

GRaceStatus::NativeType* GRaceStatus::GetNativeObject() const
{
    return IsValid() ? m_pNativeStatus : nullptr;
}

bool GRaceStatus::IsLoading() const
{
    return IsValid() && MW05::GetField<const std::uint8_t>(m_pNativeStatus, MW05::layout::RaceIsLoading) != 0;
}

ERacePlayMode GRaceStatus::GetPlayMode() const
{
    if (!IsValid())
    {
        return eRPM_Unknown;
    }
    const int mode = MW05::GetField<const int>(m_pNativeStatus, MW05::layout::RacePlayMode);
    if (mode == eRPM_Freeroam || mode == eRPM_Racing)
    {
        return static_cast<ERacePlayMode>(mode);
    }
    return eRPM_Unknown;
}

RaceContext GRaceStatus::GetContext() const
{
    // 7AB50B passes 0 to GRaceDatabase::SetRace (600AB0); 5F9EB1..5F9EBD
    // copies its context into GRaceStatus. Career is assigned 2 at 5FE469.
    if (!IsValid())
    {
        return RaceContext::Unknown;
    }
    const auto context = MW05::GetField<int>(m_pNativeStatus, MW05::layout::RaceContext);
    return context >= 0 && context <= 2 ? static_cast<RaceContext>(context) : RaceContext::Unknown;
}

bool GRaceStatus::IsActivelyRacing() const
{
    return IsValid() && MW05::GetField<const std::uint8_t>(m_pNativeStatus, MW05::layout::RaceActivelyRacing) != 0;
}

bool GRaceStatus::IsFreeroam() const
{
    return GetPlayMode() == eRPM_Freeroam;
}

bool GRaceStatus::IsRacing() const
{
    return GetPlayMode() == eRPM_Racing && IsActivelyRacing();
}

bool GRaceStatus::IsRaceTimerRunning() const
{
    return IsRacing() && MW05::GetField<const std::uint8_t>(m_pNativeStatus, MW05::layout::RaceTimerRunning) != 0;
}

bool GRaceStatus::IsDrivingSessionActive() const
{
    if (!IsValid() || IsLoading())
    {
        return false;
    }
    if (IsFreeroam())
    {
        // GRaceStatus keeps the previous event parameters and racer roster
        // alive while the post-race frontend consumes its standings. Those
        // stale fields are not proof that Free Roam is inactive and previously
        // prevented a COP* PlayerCar from being rebound after leaving a race.
        // The loading flag and native play mode are the authoritative world
        // lifetime signals here.
        return true;
    }
    return IsRacing();
}

bool GRaceStatus::SetActivelyRacing(bool bActive) const
{
    const auto address = GameMemory::Rebase(MW05::address::function::RaceStatusSetActivelyRacing);
    const auto* code = reinterpret_cast<const std::uint8_t*>(address);
    if (!IsValid() || !GameMemory::IsReadable(code, sizeof(MW05::profile::kExpectedRaceStatusSetActivelyRacingPrologue)) ||
        std::memcmp(
            code,
            MW05::profile::kExpectedRaceStatusSetActivelyRacingPrologue,
            sizeof(MW05::profile::kExpectedRaceStatusSetActivelyRacingPrologue)
        ) != 0)
    {
        return false;
    }
    reinterpret_cast<TSetActivelyRacing>(address)(m_pNativeStatus, bActive);
    return IsActivelyRacing() == bActive;
}

native::GRaceParameters* GRaceStatus::GetParameters() const
{
    if (!IsValid())
    {
        return nullptr;
    }
    native::GRaceParameters* pParameters = MW05::GetField<native::GRaceParameters*>(
        m_pNativeStatus,
        MW05::layout::RaceParameters
    );
    return GameMemory::IsReadable(pParameters) ? pParameters : nullptr;
}

int GRaceStatus::GetRaceType() const
{
    return GRaceParameters(GetParameters()).GetRaceType();
}

int GRaceStatus::GetBlacklistOpponentBin() const
{
    native::GRaceParameters* parameters = GetParameters();
    if (!IsValid() || MW05::GetField<int>(m_pNativeStatus, MW05::layout::RaceContext) != MW05::race_context::Career || !
        GameMemory::IsReadable(parameters, MW05::layout::RaceParametersReadableSize))
    {
        return 0;
    }
    // The rival PhotoFinish and leaderboard both use this compact-record bit:
    // 5FBD90..5FBDA3, called at 58E69A and 600752. Never infer a boss from
    // opponent count, vehicle model, or the player's current career bin.
    // Frontend-launched races are clones with mIndex == nullptr (602680).
    // Use the native attribute fallback too; a compact-index-only check
    // would accidentally send precisely those duels to ordinary standings.

    const auto* rivalCode = reinterpret_cast<const void*>(GameMemory::Rebase(CareerRaceProfile::IsRivalRace));
    void* index = MW05::GetField<void*>(parameters, CareerRaceProfile::ParametersIndex);
    if ((index && !GameMemory::IsReadable(index, CareerRaceProfile::IndexExtent)) || (!index && !GameMemory::IsReadable(
                                                                                   MW05::GetField<void
                                                                                       *>(
                                                                                       parameters,
                                                                                       CareerRaceProfile::ParametersAttributes
                                                                                   ),
                                                                                   CareerRaceProfile::AttributesExtent
                                                                               )) || !GameMemory::IsExecutableAddress(
            rivalCode
        ) || !GameMemory::IsReadable(rivalCode, sizeof(CareerRaceProfile::IsRivalRaceSignature)) || std::memcmp(
            rivalCode,
            CareerRaceProfile::IsRivalRaceSignature,
            sizeof(CareerRaceProfile::IsRivalRaceSignature)
        ))
    {
        return 0;
    }
    if (!reinterpret_cast<bool(NFSMOD_THISCALL*)(void*)>(GameMemory::Rebase(CareerRaceProfile::IsRivalRace))(parameters))
    {
        return 0;
    }

    return GRaceBin::FindForEvent(parameters).GetNumber();
}

bool GRaceStatus::IsFinalBossRace() const
{
    if (!GetBlacklistOpponentBin())
    {
        return false;
    }
    auto* parameters = GetParameters();
    // Frontend clones can have no compact index. Resolve their event through
    // the native attribute fallback, as career result recording already does.
    const auto eventKey = GRaceParameters(parameters).GetEventKey();
    if (!eventKey)
    {
        return false;
    }
    const auto bin = GRaceBin::FindForEvent(parameters);
    const auto count = bin.GetRivalRaceCount();
    if (!count)
    {
        return false;
    }
    const auto lastKey = bin.GetRivalRaceKey(count - 1u);
    return lastKey && lastKey == eventKey;
}

bool GRaceStatus::CanNotifyRaceAbandoned() const
{
    const auto matches = [](std::uintptr_t address, const std::uint8_t* bytes, std::size_t size)
    {
        const auto* code = reinterpret_cast<const void*>(GameMemory::Rebase(address));
        return GameMemory::IsExecutableAddress(code) && GameMemory::IsReadable(code, size) && std::memcmp(
                   code,
                   bytes,
                   size
               ) == 0;
    };
    return IsValid() && !IsLoading() && GetPlayMode() == eRPM_Racing && matches(
               CareerRaceProfile::ConstructAbandonedMessage,
               CareerRaceProfile::ConstructAbandonedMessageSignature,
               sizeof(CareerRaceProfile::ConstructAbandonedMessageSignature)
           ) && matches(
               CareerRaceProfile::SendRaceFlowMessage,
               CareerRaceProfile::SendRaceFlowMessageSignature,
               sizeof(CareerRaceProfile::SendRaceFlowMessageSignature)
           ) && matches(
               CareerRaceProfile::ConstructUnpauseEvent,
               CareerRaceProfile::ConstructUnpauseEventSignature,
               sizeof(CareerRaceProfile::ConstructUnpauseEventSignature)
           ) && matches(
               MW05::address::function::AllocateEvent,
               MW05::profile::kExpectedAllocateEventPrologue,
               sizeof(MW05::profile::kExpectedAllocateEventPrologue)
           );
}

bool GRaceStatus::NotifyRaceAbandoned() const
{
    if (!CanNotifyRaceAbandoned())
    {
        return false;
    }
    // Pause-menu "quit race to free roam", 550319..550369: EUnPause then
    // MNotifyRaceAbandoned to the race-flow recipient. The script owns world
    // teardown. Deliberately omit 603220: it erases the RACER's rival-series
    // records. This sends abandonment, not race completion or victory.
    void* event = reinterpret_cast<TAllocateEvent>(GameMemory::Rebase(MW05::address::function::AllocateEvent))(
        CareerRaceProfile::UnpauseEventSize
    );
    if (!GameMemory::IsReadable(event, CareerRaceProfile::UnpauseEventSize))
    {
        return false;
    }
    reinterpret_cast<void*(NFSMOD_THISCALL*)(void*)>(GameMemory::Rebase(CareerRaceProfile::ConstructUnpauseEvent))(event);
    alignas(CareerRaceProfile::MessageAlignment) std::uint32_t message[CareerRaceProfile::AbandonedMessageWords]{};
    reinterpret_cast<void*(NFSMOD_THISCALL*)(void*)>(GameMemory::Rebase(CareerRaceProfile::ConstructAbandonedMessage))(message);
    reinterpret_cast<void(NFSMOD_THISCALL*)(void*, std::uint32_t)>(GameMemory::Rebase(CareerRaceProfile::SendRaceFlowMessage))(
        message,
        CareerRaceProfile::RaceFlowRecipient
    );
    return true;
}

float GRaceStatus::GetMaximumHeatLevel() const
{
    return IsRacing() ? GRaceParameters(GetParameters()).GetMaximumHeatLevel() : 0.0f;
}

std::uint32_t GRaceStatus::GetCareerCashReward() const
{
    // Native winner path 0x611B84 requires context 2 (Career), calls
    // 0x5FB920 at 0x611BA5, truncates ST(0) through _ftol at 0x611BAA,
    // then credits UserProfile+0xB4. Quick Race and Challenge give no XP.
    if (!IsValid() || MW05::GetField<const int>(m_pNativeStatus, MW05::layout::RaceContext) != MW05::race_context::Career)
    {
        return 0u;
    }
    return GRaceParameters(GetParameters()).GetCashReward();
}

int GRaceStatus::GetRacerCount() const
{
    if (!IsValid())
    {
        return 0;
    }
    int count = MW05::GetField<const int>(m_pNativeStatus, MW05::layout::RaceCount);
    if (count < 0)
    {
        return 0;
    }
    return count > MAX_RACERS ? MAX_RACERS : count;
}

bool GRaceStatus::UpdateRanks() const
{
    // Race -> freeroam may retain racers after clearing mRaceParms.
    // The stock rank update dereferences those parameters without checking.
    if (!GetParameters())
    {
        return false;
    }
    using Function = void(NFSMOD_THISCALL*)(NativeType*);
    const auto function = reinterpret_cast<Function>(GameMemory::Rebase(
        MW05::address::function::RaceStatusUpdateRanks
    ));
    function(m_pNativeStatus);
    return true;
}

bool GRaceStatus::ShowRaceOverMessage() const
{
    // NotifyRaceFinished may clear mActivelyRacing before returning. The
    // stock script still raises the race-over message afterwards, so validity
    // of the singleton—not the transient racing flag—is the correct guard.
    if (!IsValid())
    {
        return false;
    }

    const auto showMessage = reinterpret_cast<TShowRaceOverMessage>(GameMemory::Rebase(
        MW05::address::function::ShowRaceOverMessage
    ));
    if (!GameMemory::IsExecutableAddress(reinterpret_cast<void*>(showMessage)))
    {
        return false;
    }

    showMessage();
    return true;
}

bool GRaceStatus::ShowPostRaceResults() const
{
    // EShowRaceOverMessage and EShowResults are distinct native events. The
    // former displays the position banner; the latter synchronously opens
    // PostRace_Results.fng. Police objectives do not pass through the stock
    // HUD action that normally constructs EShowResults, so reproduce that
    // final event explicitly.
    const auto allocateAddress = GameMemory::Rebase(MW05::address::function::AllocateEvent);
    const auto constructAddress = GameMemory::Rebase(MW05::address::function::ConstructShowResultsEvent);
    const auto* allocateCode = reinterpret_cast<const std::uint8_t*>(allocateAddress);
    const auto* constructCode = reinterpret_cast<const std::uint8_t*>(constructAddress);
    if (!IsValid() || !GameMemory::IsReadable(allocateCode, sizeof(MW05::profile::kExpectedAllocateEventPrologue)) ||
        std::memcmp(
            allocateCode,
            MW05::profile::kExpectedAllocateEventPrologue,
            sizeof(MW05::profile::kExpectedAllocateEventPrologue)
        ) != 0 || !GameMemory::IsReadable(constructCode, sizeof(MW05::profile::kExpectedConstructShowResultsEventPrologue)) ||
        std::memcmp(
            constructCode,
            MW05::profile::kExpectedConstructShowResultsEventPrologue,
            sizeof(MW05::profile::kExpectedConstructShowResultsEventPrologue)
        ) != 0)
    {
        return false;
    }

    constexpr std::size_t SHOW_RESULTS_EVENT_SIZE = 0x10u;
    constexpr int POST_RACE_RESULTS = 0;
    // The stock constructor's second argument suppresses the transition when
    // the ordinary frontend gate is closed. That gate is already closed by
    // SetActivelyRacing(false) in the police finish path, so false selects
    // the constructor's native forced-transition branch.
    constexpr bool RESPECT_FRONTEND_GATE = false;

    void* pEvent = reinterpret_cast<TAllocateEvent>(allocateAddress)(SHOW_RESULTS_EVENT_SIZE);
    if (!GameMemory::IsReadable(pEvent, SHOW_RESULTS_EVENT_SIZE))
    {
        return false;
    }

    reinterpret_cast<TConstructShowResultsEvent>(constructAddress)(pEvent, POST_RACE_RESULTS, RESPECT_FRONTEND_GATE);
    return true;
}

bool GRaceStatus::ShowWinningPostRaceScreen() const
{
    const auto address = GameMemory::Rebase(MW05::address::function::ShowWinningPostRaceScreen);
    const auto* code = reinterpret_cast<const std::uint8_t*>(address);
    if (!IsValid() || !GetParameters() || !GameMemory::IsExecutableAddress(reinterpret_cast<void*>(address)) || !
        GameMemory::IsReadable(code, sizeof(MW05::profile::kExpectedShowWinningPostRaceScreen)) || std::memcmp(
            code,
            MW05::profile::kExpectedShowWinningPostRaceScreen,
            sizeof(MW05::profile::kExpectedShowWinningPostRaceScreen)
        ) != 0)
    {
        return false;
    }
    if (!SetActivelyRacing(false))
    {
        return false;
    }
    using Function = void(NFSMOD_CDECL*)();
    reinterpret_cast<Function>(address)();
    return true;
}

GRacerInfo GRaceStatus::GetRacer(int nIndex) const
{
    return nIndex >= 0 && nIndex < GetRacerCount() ? GRacerInfo(m_pNativeStatus, nIndex) : GRacerInfo();
}

GRacerInfo GRaceStatus::FindRacer(native::ISimable* pSimable) const
{
    if (!pSimable)
    {
        return {};
    }
    for (int i = 0; i < GetRacerCount(); ++i)
    {
        GRacerInfo racer = GetRacer(i);
        if (racer.GetSimable() == pSimable)
        {
            return racer;
        }
    }
    return {};
}

bool GRaceStatus::ContainsRacer(native::ISimable* pSimable) const
{
    return FindRacer(pSimable).IsValid();
}
} // namespace NFSMODSDK::MW05
