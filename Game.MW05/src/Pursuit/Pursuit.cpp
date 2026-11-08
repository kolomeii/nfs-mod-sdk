#include <NFSMODSDK/Game.MW05/Pursuit/PursuitAbi.h>
#include <NFSMODSDK/Game.MW05/Pursuit/Pursuit.h>
#include <NFSMODSDK/Game.MW05/Pursuit/IPursuit.h>
#include <NFSMODSDK/Game.MW05/Pursuit/CopManager.h>
#include <NFSMODSDK/Core/Vector3.h>

#include <cmath>
#include <cstdint>
#include <cstring>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
IPursuit::IPursuit(NativeType* pNativePursuit) :
    m_pNativePursuit(pNativePursuit)
{
}

bool IPursuit::IsValid() const
{
    return GameMemory::IsReadable(m_pNativePursuit) && *reinterpret_cast<void**>(m_pNativePursuit) == reinterpret_cast<
               void*>(GameMemory::Rebase(MW05::address::vtable::PursuitInterface));
}

IPursuit::NativeType* IPursuit::GetNativeObject() const
{
    return IsValid() ? m_pNativePursuit : nullptr;
}

CAITarget IPursuit::GetTarget() const
{
    using Function = native::AITarget*(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetVirtualFunction<Function>(m_pNativePursuit, MW05::slot::PursuitTarget);
    return CAITarget(function ? function(m_pNativePursuit) : nullptr);
}

PursuitDiagnosticState IPursuit::GetDiagnosticState() const
{
    PursuitDiagnosticState state{};
    if (!IsValid())
    {
        return state;
    }
    if (GameMemory::IsReadable(m_pNativePursuit, offsetof(native::IPursuit, mCoolDownTimeRemaining) + sizeof(float)))
    {
        state.participantsReadable = true;
        state.participantCount = m_pNativePursuit->mIVehicleListSize;
        state.cooldownSecondsRemaining =
            m_pNativePursuit->mCoolDownTimeRemaining;
    }
    if (GameMemory::IsReadable(m_pNativePursuit, offsetof(native::IPursuit, mIsPerpInSight) + sizeof(std::uint8_t)))
    {
        state.perpInSight = m_pNativePursuit->mIsPerpInSight ? 1 : 0;
    }
    return state;
}

PursuitTakedownDetails IPursuit::GetTakedownDetails() const
{
    if (!IsValid()
        || !GameMemory::IsReadable(
            m_pNativePursuit, offsetof(native::IPursuit, mMostRecentCopDestroyedType) + sizeof(std::uint32_t)))
    {
        return {};
    }
    return {
        m_pNativePursuit->mMostRecentCopDestroyedType,
        m_pNativePursuit->mCopDestroyedBonusMultiplier,
        m_pNativePursuit->mMostRecentCopDestroyedRepPoints};
}

native::ISimable* IPursuit::GetTargetSimable() const
{
    return GetTarget().GetSimable();
}

PursuitFormation IPursuit::GetFormationType() const
{
    // StrategyFlow reads IPursuit +68h at 71A5BB, then passes the result
    // directly to EAXCop +A0h (RollingStrategy_InitStrategy) at 71A5FE.

    const auto method = GetMethodAddress(MW05::abi::IPursuitSlot::GetFormationType);
    if (!IsValid() || reinterpret_cast<std::uintptr_t>(method) != GameMemory::Rebase(
            MW05::address::function::PursuitFormationType
        ) || !GameMemory::MatchesCode(
            MW05::address::function::PursuitFormationType,
            MW05::abi::Pursuit::FormationTypeSignature
        ))
    {
        return PursuitFormation::None;
    }
    using Function = int(NFSMOD_THISCALL*)(native::IPursuit*);
    const int value = reinterpret_cast<Function>(method)(m_pNativePursuit);
    return value >= static_cast<int>(PursuitFormation::None) && value <= static_cast<int>(
               PursuitFormation::StaggerFollow)
               ? static_cast<PursuitFormation>(value)
               : PursuitFormation::None;
}

bool IPursuit::IsCollapseActive() const
{
    const auto method = GetMethodAddress(MW05::abi::IPursuitSlot::IsCollapseActive);
    if (!IsValid() || reinterpret_cast<std::uintptr_t>(method) != GameMemory::Rebase(
            MW05::address::function::PursuitCollapseActive
        ) || !GameMemory::MatchesCode(
            MW05::address::function::PursuitCollapseActive,
            MW05::abi::Pursuit::CollapseActiveSignature
        ))
    {
        return false;
    }
    return reinterpret_cast<bool(NFSMOD_THISCALL*)(native::IPursuit*)>(method)(m_pNativePursuit);
}

int IPursuit::GetNumCops() const
{
    using Function = int(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitCopCount
    );
    return function ? function(m_pNativePursuit) : 0;
}

native::IVehicle* IPursuit::GetCopVehicle(int index) const
{
    if (!IsValid() || !GameMemory::IsReadable(m_pNativePursuit, offsetof(native::IPursuit, mIVehicleListSize) + sizeof(int)))
    {
        return nullptr;
    }
    const int count = m_pNativePursuit->mIVehicleListSize;
    if (count < 0 || count > MW05::layout::PursuitPoliceCapacity || index < 0 || index >= count)
    {
        return nullptr;
    }
    auto** vehicles = m_pNativePursuit->mPoliceVehicles;
    return GameMemory::IsReadable(vehicles, count * sizeof(*vehicles)) ? vehicles[index] : nullptr;
}

int IPursuit::GetNumCopsDestroyed() const
{
    using Function = int(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitDestroyedCopCount
    );
    return IsValid() && function ? function(m_pNativePursuit) : 0;
}

int IPursuit::GetNumCopsRemainingInWave() const
{
    using Function = int(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitHudUnitCount
    );
    return function ? function(m_pNativePursuit) : 0;
}

float IPursuit::GetPursuitDuration() const
{
    using Function = float(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitElapsedSeconds
    );
    return function ? function(m_pNativePursuit) : 0.0f;
}

bool IPursuit::ReadOutcomeStatistics(float& duration, int& destroyedCops) const
{
    duration = -1.0f;
    destroyedCops = -1;
    using Duration = float(NFSMOD_THISCALL*)(native::IPursuit*);
    using Losses = int(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto time = GameMemory::GetExecutableVirtualFunction<Duration>(
        m_pNativePursuit,
        MW05::slot::PursuitElapsedSeconds
    );
    const auto losses = GameMemory::GetExecutableVirtualFunction<Losses>(
        m_pNativePursuit,
        MW05::slot::PursuitDestroyedCopCount
    );
    if (!IsValid() || !time || !losses)
    {
        return false;
    }
    duration = time(m_pNativePursuit);
    destroyedCops = losses(m_pNativePursuit);
    return true;
}

float IPursuit::GetEvadeLevel() const
{
    using Function = float(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::GetEvadeLevel));
    return function ? function(m_pNativePursuit) : 0.0f;
}

float IPursuit::GetCoolDownTimeRemaining() const
{
    using Function = float(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitCooldownSecondsRemaining
    );
    return function ? function(m_pNativePursuit) : 0.0f;
}

float IPursuit::GetCoolDownTimeRequired() const
{
    using Function = float(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::GetCoolDownTimeRequired));
    return function ? function(m_pNativePursuit) : 0.0f;
}

float IPursuit::GetTimeToBackupSpawned() const
{
    using Function = float(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::GetTimeToBackupSpawned));
    return function ? function(m_pNativePursuit) : 0.0f;
}

bool IPursuit::IsPerpInSight() const
{
    using Function = bool(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitPerpInSight
    );
    return function && function(m_pNativePursuit);
}

float IPursuit::GetArrestProgress() const
{
    using Function = float(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitArrestProgress
    );
    return function ? function(m_pNativePursuit) : 0.0f;
}

bool IPursuit::CanPursuitMeterShowBusted() const
{
    using Function = bool(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitCanShowBusted
    );
    return function && function(m_pNativePursuit);
}

bool IPursuit::IsPerpBusted() const
{
    using Function = bool(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(
        m_pNativePursuit,
        MW05::slot::PursuitIsPerpBusted
    );
    return function && function(m_pNativePursuit);
}

PursuitStatus IPursuit::GetPursuitStatus() const
{
    using Function = int(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(m_pNativePursuit, MW05::slot::PursuitStatus);
    if (!function)
    {
        return PursuitStatus::Unknown;
    }
    const int value = function(m_pNativePursuit);
    return value >= static_cast<int>(PursuitStatus::InitialChase) && value <= static_cast<int>(PursuitStatus::Evaded)
               ? static_cast<PursuitStatus>(value)
               : PursuitStatus::Unknown;
}

bool IPursuit::IsInCooldown() const
{
    return GetPursuitStatus() == PursuitStatus::Cooldown;
}

bool IPursuit::ShouldEnd() const
{
    using Function = bool(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::ShouldEnd));
    return function && function(m_pNativePursuit);
}

bool IPursuit::AddVehicle(native::IVehicle* pVehicle) const
{
    using Function = bool(NFSMOD_THISCALL*)(native::IPursuit*, native::IVehicle*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::AddVehicle));
    return function && pVehicle && function(m_pNativePursuit, pVehicle);
}

bool IPursuit::RemoveVehicle(native::IVehicle* pVehicle) const
{
    using Function = bool(NFSMOD_THISCALL*)(native::IPursuit*, native::IVehicle*);
    const auto function = GameMemory::GetVirtualFunction<Function>(m_pNativePursuit, MW05::slot::PursuitRemoveVehicle);
    return function && pVehicle && function(m_pNativePursuit, pVehicle);
}

bool IPursuit::AddRoadBlock(native::IRoadBlock* pRoadBlock) const
{
    using Function = void(NFSMOD_THISCALL*)(native::IPursuit*, native::IRoadBlock*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::AddRoadBlock));
    if (!function || !pRoadBlock)
    {
        return false;
    }
    function(m_pNativePursuit, pRoadBlock);
    return true;
}

int IPursuit::RequestRoadBlock() const
{
    using Function = int(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::RequestRoadBlock));
    return function ? function(m_pNativePursuit) : 0;
}

bool IPursuit::CanRequestEquipmentRoadblocks()
{
    using Layout = MW05::abi::Pursuit;
    return GameMemory::MatchesCode(Layout::RoadblockGetter, Layout::RoadblockSignature) &&
        GameMemory::MatchesCode(Layout::ManagerRoadblockRequestCall, Layout::ManagerRoadblockRequestSignature) &&
        GameMemory::MatchesCode(Layout::ManagerRoadblockPlacementCall, Layout::ManagerRoadblockPlacementSignature) &&
        GameMemory::MatchesCode(Layout::RoadblockPendingGetter, Layout::RoadblockPendingSignature) &&
        GameMemory::MatchesCode(Layout::RoadblockCountGetter, Layout::RoadblockCountSignature) &&
        GameMemory::MatchesCode(Layout::RequestPendingRead, Layout::RequestPendingReadSignature);
}

bool IPursuit::ReadRoadblockState(bool& active, bool& pending, int& deployed) const
{
    using Layout = MW05::abi::Pursuit;
    if (!IsValid() || !GameMemory::MatchesCode(Layout::RoadblockGetter, Layout::RoadblockSignature) ||
        !GameMemory::MatchesCode(Layout::RoadblockPendingGetter, Layout::RoadblockPendingSignature) ||
        !GameMemory::MatchesCode(Layout::RoadblockCountGetter, Layout::RoadblockCountSignature)) return false;
    using GetBlock = native::IRoadBlock*(NFSMOD_THISCALL*)(native::IPursuit*);
    using GetPending = bool(NFSMOD_THISCALL*)(native::IPursuit*);
    using GetCount = int(NFSMOD_THISCALL*)(native::IPursuit*);
    active = reinterpret_cast<GetBlock>(GameMemory::Rebase(Layout::RoadblockGetter))(m_pNativePursuit) != nullptr;
    pending = reinterpret_cast<GetPending>(GameMemory::Rebase(Layout::RoadblockPendingGetter))(m_pNativePursuit);
    deployed = reinterpret_cast<GetCount>(GameMemory::Rebase(Layout::RoadblockCountGetter))(m_pNativePursuit);
    return deployed >= 0;
}

bool IPursuit::BeginEquipmentRoadblockRequest() const
{
    bool active = false, pending = false;
    int deployed = 0;
    const auto manager = CAICopManager::Get();
    if (!CanRequestEquipmentRoadblocks() || !manager.IsValid() || manager.GetSupportRequestPursuit() ||
        !ReadRoadblockState(active, pending, deployed) || active || pending) return false;
    // This is the next-request flag consumed by RequestRoadBlock, not a
    // spawn command. Arm the explicit player request; the manager still runs
    // the native Heat, timer and active-block checks at 4194B4..41951F.
    // Calling RequestRoadBlock here would race its normal per-frame poll and
    // discard its return value (4), which only the manager can consume safely.
    m_pNativePursuit->mNextRoadblockRequest = 1;
    return true;
}

bool IPursuit::CancelEquipmentRoadblockRequest() const
{
    bool active = false, pending = false;
    int deployed = 0;
    const auto manager = CAICopManager::Get();
    if (!manager.IsValid() || !ReadRoadblockState(active, pending, deployed) || active) return false;
    // Only called by the owner of a request admitted from an empty state.
    // Native placement is synchronous in the manager update (43EC35); its
    // failed attempt retains +BC for retry, so clear that queue as well.
    manager.ClearSupportRequestIf(m_pNativePursuit);
    m_pNativePursuit->mNextRoadblockRequest = 0;
    return true;
}

native::GroundSupportRequest* IPursuit::RequestGroundSupport() const
{
    using Function = native::GroundSupportRequest*(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::RequestGroundSupport));
    return function ? function(m_pNativePursuit) : nullptr;
}

void IPursuit::ClearGroundSupportRequest() const
{
    using Function = void(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::ClearGroundSupportRequest));
    if (function)
    {
        function(m_pNativePursuit);
    }
}

void IPursuit::EndCurrentFormation() const
{
    using Function = void(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::EndCurrentFormation));
    if (function)
    {
        function(m_pNativePursuit);
    }
}

void IPursuit::BailPursuit() const
{
    using Function = void(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::BailPursuit));
    if (function)
    {
        function(m_pNativePursuit);
    }
}

void IPursuit::EndPursuitEnteringSafehouse() const
{
    using Function = void(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::EndPursuitEnteringSafehouse));
    if (function)
    {
        function(m_pNativePursuit);
    }
}

void IPursuit::LockInPursuitAttribs() const
{
    using Function = void(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::LockInPursuitAttribs));
    if (function)
    {
        function(m_pNativePursuit);
    }
}

native::Attrib::Gen::pursuitlevels* IPursuit::GetPursuitLevelAttrib() const
{
    using Function = native::Attrib::Gen::pursuitlevels*(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::GetPursuitLevelAttrib));
    return function ? function(m_pNativePursuit) : nullptr;
}

bool IPursuit::IsPlayerPursuit() const
{
    using Function = bool(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::IsPlayerPursuit));
    return function && function(m_pNativePursuit);
}

void IPursuit::SetBustedTimerToZero() const
{
    using Function = void(NFSMOD_THISCALL*)(native::IPursuit*);
    const auto function = reinterpret_cast<Function>(GetMethodAddress(MW05::abi::IPursuitSlot::SetBustedTimerToZero));
    if (function)
    {
        function(m_pNativePursuit);
    }
}

bool IPursuit::ReportPerpSighted() const
{
    if (!IsValid() || !GameMemory::IsReadable(
            m_pNativePursuit,
            offsetof(native::IPursuit, mTimeSinceAnyCopSawPerp) + sizeof(float)
        ))
    {
        return false;
    }

    m_pNativePursuit->mIsPerpInSight = 1u;
    m_pNativePursuit->mHiddenZoneTime = 0.0f;
    m_pNativePursuit->mTimeSinceAnyCopSawPerp = 0.0f;

    native::AITarget* target = GetTarget().GetNativeObject();
    if (GameMemory::IsReadable(target, MW05::layout::PursuitTargetPosition + sizeof(Vector3)))
    {
        std::memcpy(
            reinterpret_cast<std::uint8_t*>(&m_pNativePursuit->mLastKnownLocation),
            reinterpret_cast<const std::uint8_t*>(target) + MW05::layout::PursuitTargetPosition,
            sizeof(Vector3)
        );
    }
    return true;
}

bool IPursuit::RestoreActiveChase() const
{
    if (!IsValid() || GetPursuitStatus() != PursuitStatus::Cooldown || !GameMemory::IsReadable(
            m_pNativePursuit,
            offsetof(native::IPursuit, mPursuitStatus) + sizeof(int)
        ))
    {
        return false;
    }

    // These are the three pursuit-interface writes made by the supported
    // build's native active transition at 0x444C47..0x444C59. Keeping the
    // transaction together is
    // important: SoundAI reads PursuitState, while the HUD consumes the two
    // cooldown presentation fields.
    m_pNativePursuit->mPursuitMeterModeTimer = 0.0f;
    m_pNativePursuit->mCoolDownMeterDisplayed = 0u;
    m_pNativePursuit->mPursuitStatus = static_cast<int>(PursuitStatus::InitialChase);
    return true;
}

bool IPursuit::ReadRuntimeState(PursuitRuntimeState& state) const
{
    if (!IsValid() || !GameMemory::IsReadable(m_pNativePursuit, offsetof(native::IPursuit, mEnterSafehouseOnDestruct) + 1u))
    {
        return false;
    }

    state = {};
    state.status = GetPursuitStatus();
    state.target = GetTarget().GetNativeObject();
    state.targetSimable = GetTargetSimable();
    state.currentLevel = m_pNativePursuit->mCurrentPursuitLevel;
    state.copCount = GetNumCops();
    state.fullyEngagedCopCount = m_pNativePursuit->mNumCopsFullyEngaged;
    state.helicopterSpawnCount = m_pNativePursuit->mNumHeliSpawns;
    state.copsNeeded = m_pNativePursuit->mNumCopsNeeded;
    state.copsRequiredToEvade = m_pNativePursuit->mNumCopsRequiredToEvade;
    state.fullyEngagedCopsEvaded = m_pNativePursuit->mNumFullyEngagedCopsEvaded;
    state.copsToTriggerBackup = m_pNativePursuit->mNumCopsToTriggerBackupTime;
    state.spawnCopTimer = m_pNativePursuit->mSpawnCopTimer;
    state.baseHeat = m_pNativePursuit->mBaseHeat;
    state.maximumHeat = m_pNativePursuit->mMaximumHeat;
    state.heatScale = m_pNativePursuit->mHeatScale;
    state.pursuitDuration = GetPursuitDuration();
    state.evadeLevel = GetEvadeLevel();
    state.cooldownRemaining = GetCoolDownTimeRemaining();
    state.cooldownRequired = GetCoolDownTimeRequired();
    state.pursuitMeter = m_pNativePursuit->mPursuitMeter;
    state.bustedTimer = m_pNativePursuit->mBustedTimer;
    state.bustedIncrement = m_pNativePursuit->mBustedIncrement;
    state.backupCountdown = GetTimeToBackupSpawned();
    state.minimumDistanceToTarget = m_pNativePursuit->mMinDistanceToTarget;
    state.hiddenZoneTime = m_pNativePursuit->mHiddenZoneTime;
    state.timeSinceAnyCopSawPerp = m_pNativePursuit->mTimeSinceAnyCopSawPerp;
    std::memcpy(
        state.lastKnownLocation,
        reinterpret_cast<const std::uint8_t*>(&m_pNativePursuit->mLastKnownLocation),
        sizeof(state.lastKnownLocation)
    );
    state.perpInSight = IsPerpInSight();
    state.perpBusted = IsPerpBusted();
    state.bailed = m_pNativePursuit->mIsPursuitBailed != 0;
    state.collapseActive = m_pNativePursuit->mCollapseActive != 0;
    state.enterSafehouseOnDone = m_pNativePursuit->mEnterSafehouseOnDestruct != 0;
    return true;
}

bool IPursuit::SetHeatRange(float minimum, float maximum) const
{
    if (!IsValid() || !GameMemory::IsReadable(m_pNativePursuit, offsetof(native::IPursuit, mMaximumHeat) + sizeof(float)) || !
        std::isfinite(minimum) || !std::isfinite(maximum) || minimum < 1.0f || maximum < minimum)
    {
        return false;
    }
    // 0x443DC3..0x443DE7 clamps the incremented target heat to these
    // IPursuit-relative bounds before invoking IPerpetrator::SetHeat.
    m_pNativePursuit->mBaseHeat = minimum;
    m_pNativePursuit->mMaximumHeat = maximum;
    return true;
}

void* IPursuit::GetMethodAddress(MW05::abi::IPursuitSlot method) const
{
    const auto slot = static_cast<std::size_t>(method);
    if (!IsValid() || slot >= static_cast<std::size_t>(MW05::abi::IPursuitSlot::Count))
    {
        return nullptr;
    }
    const auto function = GameMemory::GetVirtualFunction<void*>(m_pNativePursuit, slot);
    return GameMemory::IsExecutableAddress(function) ? function : nullptr;
}
} // namespace NFSMODSDK::MW05
