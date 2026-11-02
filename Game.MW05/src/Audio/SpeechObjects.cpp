#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/SpeechObjects.h>
#include <NFSMODSDK/Game.MW05/Audio/VoiceRegistry.h>
#include <NFSMODSDK/Game.MW05/Audio/PoliceSpeechEvents.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Audio/SoundAIAbi.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>
#include <NFSMODSDK/Game.MW05/Audio/PoliceSpeechAbi.h>

namespace NFSMODSDK::MW05
{
bool SoundAI::ReadVoiceActors(VoiceActorPair** begin, VoiceActorPair** end) const
{
    native::SoundAI* soundAi = GetNativeObject();
    constexpr int kMaximumVoiceActors = 64;
    if (!soundAi)
    {
        return false;
    }

    auto* first = MW05::GetField<VoiceActorPair*>(soundAi, MW05::layout::SoundAiActorMapBegin);
    auto* last = MW05::GetField<VoiceActorPair*>(soundAi, MW05::layout::SoundAiActorMapEnd);
    auto* capacity = MW05::GetField<VoiceActorPair*>(soundAi, MW05::layout::SoundAiActorMapCapacity);
    if (!first && !last && !capacity)
    {
        if (begin)
        {
            *begin = nullptr;
        }
        if (end)
        {
            *end = nullptr;
        }
        return true;
    }
    if (!first || last < first || capacity < last)
    {
        return false;
    }

    const auto count = last - first;
    const auto capacityCount = capacity - first;
    if (count < 0 || count > kMaximumVoiceActors || capacityCount < count || capacityCount > kMaximumVoiceActors)
    {
        return false;
    }
    if (count > 0 && !GameMemory::IsReadable(first, static_cast<std::size_t>(count) * sizeof(VoiceActorPair)))
    {
        return false;
    }
    if (begin)
    {
        *begin = first;
    }
    if (end)
    {
        *end = last;
    }
    return true;
}

float SoundAI::GetNearestCopDistance() const
{
    return MW05::GetField<float>(m_object, MW05::layout::SoundAiNearestCopDistance);
}

int SoundAI::GetCopObservationCount() const
{
    return MW05::GetField<std::uint16_t>(m_object, MW05::layout::SoundAiCopObservationCount);
}

float SoundAI::GetSpeedMph() const
{
    return MW05::GetField<float>(m_object, MW05::layout::SoundAiPerpSpeedMph);
}

SoundAI SoundAI::CreateFromActivity(native::IActivity* activity)
{
    if (!IsSupportedActivity(activity))
    {
        return SoundAI{};
    }
    auto* primary = reinterpret_cast<std::uint8_t*>(activity) - MW05::layout::SoundAiActivityInterface;
    return SoundAI(reinterpret_cast<native::SoundAI*>(primary));
}

bool SoundAI::IsSupportedActivity(native::IActivity* activity)
{
    if (!GameMemory::IsReadable(activity))
    {
        return false;
    }
    auto** table = *reinterpret_cast<void***>(activity);
    if (table != reinterpret_cast<void**>(GameMemory::Rebase(MW05::address::vtable::SoundAiActivity)) || !
        GameMemory::IsReadable(table + MW05::slot::ActivityDetach, sizeof(void*)))
    {
        return false;
    }
    return table[MW05::slot::ActivityAttach] == reinterpret_cast<void*>(
               GameMemory::Rebase(MW05::address::function::SoundAiActivityAttach)) && table[MW05::slot::ActivityDetach]
           == reinterpret_cast<void*>(GameMemory::Rebase(MW05::address::function::SoundAiActivityDetach)) &&
           GameMemory::IsExecutableAddress(table[MW05::slot::ActivityAttach]) && GameMemory::IsExecutableAddress(
               table[MW05::slot::ActivityDetach]
           );
}

bool SoundAI::IsValid() const

{
    if (!GameMemory::IsReadable(m_object, MW05::layout::SoundAiObjectSize))
    {
        return false;
    }
    auto** table = *reinterpret_cast<void***>(m_object);
    if (table != reinterpret_cast<void**>(GameMemory::Rebase(MW05::address::vtable::SoundAi)))
    {
        return false;
    }
    auto* activity = reinterpret_cast<native::IActivity*>(
        reinterpret_cast<std::uint8_t*>(m_object) + MW05::layout::SoundAiActivityInterface);
    return IsSupportedActivity(activity);
}

native::IActivity* SoundAI::GetActivity() const
{
    if (!IsValid())
    {
        return nullptr;
    }
    return reinterpret_cast<native::IActivity*>(reinterpret_cast<std::uint8_t*>(m_object) +
                                                MW05::layout::SoundAiActivityInterface);
}


void SoundAI::AddCop(native::IVehicle* vehicle) const
{
    using Call = void(NFSMOD_THISCALL*)(void*, void*);
    GameMemory::GetRebasedFunction<Call>(MW05::address::function::SoundAiAddNewCop)(m_object, vehicle);
}

void SoundAI::RemoveCop(std::uint32_t actorId) const
{
    using Call = void(NFSMOD_THISCALL*)(void*, std::uint32_t);
    GameMemory::GetRebasedFunction<Call>(MW05::address::function::SoundAiRemoveCop)(m_object, actorId);
}

bool SoundAI::MakeLeader(native::EAXCop* actor) const
{
    using Call = bool(NFSMOD_THISCALL*)(void*, void*);
    return GameMemory::GetRebasedFunction<Call>(MW05::address::function::SoundAiMakeLeader)(m_object, actor);
}

bool SoundAI::ExchangeFreeVoice(EAXCop actor, int wantedId) const
{
    if (!IsValid() || !actor.IsValid())
    {
        return false;
    }
    auto* first = MW05::GetField<int*>(m_object, MW05::abi::SoundAI::VoiceBegin);
    auto* last = MW05::GetField<int*>(m_object, MW05::abi::SoundAI::VoiceEnd);
    const auto bytes = reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first);
    if (actor.GetVoiceId() <= 0 || !first || bytes > 64u || bytes % sizeof(int) || !
        GameMemory::IsReadable(first, bytes))
    {
        return false;
    }

    const auto registry = VoiceRegistry::Get();
    if (!registry.CanExchange())
    {
        return false;
    }
    // Exchange with the free voice pool, preserving ownership and capacity.
    // Only exchange a voice present in the free pool.
    for (auto* item = first; item != last; ++item)
    {
        if (*item == wantedId)
        {
            registry.Unregister(actor.GetVoiceId());
            *item = actor.GetVoiceId();
            actor.SetVoiceId(wantedId);
            registry.Register(actor.GetVoiceId());
            return true;
        }
    }
    return false;
}

native::SpeechDispatcher* SoundAI::GetDispatcher() const
{
    return MW05::GetField<native::SpeechDispatcher*>(m_object, MW05::layout::SoundAiDispatch);
}

native::EAXCop* SoundAI::GetLeader() const
{
    return MW05::GetField<native::EAXCop*>(m_object, MW05::layout::SoundAiLeader);
}

native::EAXCop* SoundAI::GetLatestCop() const
{
    return MW05::GetField<native::EAXCop*>(m_object, MW05::layout::SoundAiLatestCop);
}

native::IPursuit* SoundAI::GetPursuit() const
{
    return MW05::GetField<native::IPursuit*>(m_object, MW05::layout::SoundAiPursuit);
}

native::IPursuit* SoundAI::GetAiPursuit() const
{
    return MW05::GetField<native::IPursuit*>(m_object, MW05::layout::SoundAiAiPursuit);
}

native::StrategyFlow* SoundAI::GetStrategyFlow() const
{
    return MW05::GetField<native::StrategyFlow*>(m_object, MW05::layout::SoundAiStrategyFlow);
}

native::RoadblockFlow* SoundAI::GetRoadblockFlow() const
{
    return MW05::GetField<native::RoadblockFlow*>(m_object, MW05::layout::SoundAiRoadblockFlow);
}

native::SetupFlow* SoundAI::GetSetupFlow() const
{
    return MW05::GetField<native::SetupFlow*>(m_object, MW05::layout::SoundAiSetupFlow);
}

std::uint32_t SoundAI::GetFlags() const
{
    return MW05::GetField<std::uint32_t>(m_object, MW05::layout::SoundAiFlags);
}

int SoundAI::GetFocus() const
{
    return MW05::GetField<int>(m_object, MW05::layout::SoundAiFocus);
}

int SoundAI::GetPursuitState() const
{
    return MW05::GetField<int>(m_object, MW05::layout::SoundAiPursuitState);
}

void SoundAI::SetPursuit(native::IPursuit* value) const
{
    MW05::GetField<native::IPursuit*>(m_object, MW05::layout::SoundAiPursuit) = value;
}

void SoundAI::SetPursuitState(int value) const
{
    MW05::GetField<int>(m_object, MW05::layout::SoundAiPursuitState) = value;
}

void SoundAI::SetFocus(int value) const
{
    MW05::GetField<int>(m_object, MW05::layout::SoundAiFocus) = value;
}

void SoundAI::SetFlags(std::uint32_t value) const
{
    MW05::GetField<std::uint32_t>(m_object, MW05::layout::SoundAiFlags) = value;
}

bool SoundAI::DescribeVehiclePaint(native::IVehicle* vehicle) const
{
    using SoundAIProfile = MW05::abi::SoundAI;
    auto*& description = MW05::GetField<VehiclePaintDescription*>(m_object, SoundAIProfile::PaintDescription);
    if (!GameMemory::MatchesCode(SoundAIProfile::DescribeVehiclePaint, SoundAIProfile::DescribeVehiclePaintSignature) || !
        GameMemory::MatchesCode(SoundAIProfile::Allocate, SoundAIProfile::AllocateSignature))
    {
        return false;
    }
    if (!description)
    {
        // Use the allocator paired with SoundAIProfile's native cleanup (652B00).
        description = static_cast<VehiclePaintDescription*>(GameMemory::GetRebasedFunction<void*(NFSMOD_CDECL*)(unsigned)>(
            SoundAIProfile::Allocate
        )(sizeof(VehiclePaintDescription)));
    }
    if (!GameMemory::IsReadable(description, sizeof(VehiclePaintDescription)))
    {
        return false;
    }
    description->color = 0;
    description->flags = 0;
    GameMemory::GetRebasedFunction<bool(NFSMOD_THISCALL*)(void*, native::IVehicle*, VehiclePaintDescription*)>(
        SoundAIProfile::DescribeVehiclePaint
    )(m_object, vehicle, description);

    return true;
}

void SoundAI::SetHeat(int value) const
{
    MW05::GetField<int>(m_object, MW05::layout::SoundAiHeat) = value;
}

void SoundAI::SetSpeedMph(float value) const
{
    MW05::GetField<float>(m_object, MW05::layout::SoundAiPerpSpeedMph) = value;
}

void SoundAI::SetPosition(const Vector3& value) const
{
    MW05::GetField<Vector3>(m_object, MW05::abi::SoundAI::Position) = value;
}

void SoundAI::SetHeading(const Vector3& value) const
{
    MW05::GetField<Vector3>(m_object, MW05::abi::SoundAI::Heading) = value;
}

void SoundAI::SetDirection(int value) const
{
    MW05::GetField<int>(m_object, MW05::abi::SoundAI::Direction) = value;
}

void SoundAI::SetStreet(int value) const
{
    MW05::GetField<int>(m_object, MW05::abi::SoundAI::Street) = value;
}

int SoundAI::GetDirection() const
{
    return MW05::GetField<int>(m_object, MW05::abi::SoundAI::Direction);
}

int SoundAI::GetStreet() const
{
    return MW05::GetField<int>(m_object, MW05::abi::SoundAI::Street);
}

VehiclePaintDescription* SoundAI::GetPaintDescription() const
{
    return MW05::GetField<VehiclePaintDescription*>(m_object, MW05::abi::SoundAI::PaintDescription);
}

void* SoundAI::GetModelAttributes() const
{
    return MW05::GetField<void*>(m_object, MW05::abi::SoundAI::ModelAttributes);
}

bool EAXCop::IsValid() const
{
    if (!GameMemory::IsReadable(m_object, MW05::layout::EaxCopObjectSize))
    {
        return false;
    }
    auto** table = *reinterpret_cast<void***>(m_object);
    return table == reinterpret_cast<void**>(GameMemory::Rebase(MW05::address::vtable::EaxCop)) &&
           GameMemory::IsReadable(table, MW05::slot::EaxCopMethodCount * sizeof(void*));
}

std::uintptr_t EAXCop::GetMethodAddress(std::size_t slot) const
{
    if (!IsValid() || slot >= MW05::slot::EaxCopMethodCount)
    {
        return 0u;
    }
    auto** table = *reinterpret_cast<void***>(m_object);
    return GameMemory::IsExecutableAddress(table[slot]) ? reinterpret_cast<std::uintptr_t>(table[slot]) : 0u;
}

bool EAXCop::SetupBullhorn() const
{
    const auto function = GetMethodAddress(MW05::slot::EaxCopSetupBullhorn);
    if (function != GameMemory::Rebase(MW05::address::function::EaxCopSetupBullhorn) || !GameMemory::MatchesCode(
            MW05::address::function::EaxCopSetupBullhorn,
            MW05::profile::kExpectedEaxCopSetupBullhornPrologue
        ))
    {
        return false;
    }
    using Setup = void(NFSMOD_THISCALL*)(void*);
    reinterpret_cast<Setup>(function)(m_object);
    return true;
}

bool EAXCop::SupportsReport(const PoliceSpeechSpec& report) const
{
    return IsValid() && report.arguments <= 2 && GameMemory::MatchesBytes(
               reinterpret_cast<void*>(GameMemory::Rebase(report.method)),
               report.signature.data(),
               report.signature.size()
           );
}

bool EAXCop::Report(const PoliceSpeechSpec& report, std::uint32_t argument, std::uint32_t secondArgument) const
{
    if (!SupportsReport(report))
    {
        return false;
    }
    if (report.arguments == 0)
    {
        GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*)>(report.method)(m_object);
    }
    else if (report.arguments == 1)
    {
        GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*, std::uint32_t)>(report.method)(m_object, argument);
    }
    else
    {
        GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*, std::uint32_t, std::uint32_t)>(report.method)(
            m_object,
            argument,
            secondArgument
        );
    }
    return true;
}

bool EAXCop::ReportSpikeStripDeployment() const
{
    using Profile = MW05::abi::PoliceSpeech;
    // Same actor ID and selector used by EAXCop::RBApproach. Do not fabricate
    // a native roadblock or report TireBlow/RBEngage when merely placing a belt.
    if (!IsValid() || !GameMemory::IsReadable(m_object, Profile::ActorIdOffset + sizeof(std::uint32_t))
        || !GameMemory::MatchesCode(Profile::SubmitAddress, Profile::SubmitSignature)) return false;
    const std::uint32_t parameters[] = {MW05::GetField<std::uint32_t>(m_object, Profile::ActorIdOffset), 2};
    Profile::Submit(sizeof(parameters), parameters,
        reinterpret_cast<void*>(GameMemory::Rebase(Profile::ApproachDescriptor)),
        reinterpret_cast<void*>(GameMemory::Rebase(Profile::ApproachState)), m_object);
    return true;
}

bool EAXCop::ReportLocation() const
{
    using Profile = MW05::abi::SoundAI;
    if (GetMethodAddress(Profile::ReportLocationSlot) != GameMemory::Rebase(Profile::ReportLocation) || !
        GameMemory::MatchesCode(Profile::ReportLocation, Profile::ReportLocationSignature))
    {
        return false;
    }
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*)>(Profile::ReportLocation)(m_object);
    return true;
}

bool EAXCop::ReportManeuver(EPoliceSuspectManeuver maneuver) const
{
    std::size_t slot = 0;
    std::uintptr_t preferredAddress = 0;
    const std::uint8_t* expected = nullptr;
    std::size_t expectedSize = 0;
    switch (maneuver)
    {
    case EPoliceSuspectManeuver::Brake:
        slot = MW05::slot::EaxCopReportSuspectBrake;
        preferredAddress = MW05::address::function::EaxCopReportSuspectBrake;
        expected = MW05::profile::kExpectedEaxCopReportSuspectBrakePrologue;
        expectedSize = sizeof(MW05::profile::kExpectedEaxCopReportSuspectBrakePrologue);
        break;
    case EPoliceSuspectManeuver::UTurn:
        slot = MW05::slot::EaxCopReportSuspectUTurn;
        preferredAddress = MW05::address::function::EaxCopReportSuspectUTurn;
        expected = MW05::profile::kExpectedEaxCopReportSuspectUTurnPrologue;
        expectedSize = sizeof(MW05::profile::kExpectedEaxCopReportSuspectUTurnPrologue);
        break;
    case EPoliceSuspectManeuver::Behaviour:
        slot = MW05::slot::EaxCopReportSuspectBehaviour;
        preferredAddress = MW05::address::function::EaxCopReportSuspectBehaviour;
        expected = MW05::profile::kExpectedEaxCopReportSuspectBehaviourPrologue;
        expectedSize = sizeof(MW05::profile::kExpectedEaxCopReportSuspectBehaviourPrologue);
        break;
    }

    if (!preferredAddress || GetMethodAddress(slot) != GameMemory::Rebase(preferredAddress) || !GameMemory::MatchesCode(
            preferredAddress,
            expected,
            expectedSize
        ))
    {
        return false;
    }
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*)>(preferredAddress)(m_object);
    return true;
}

bool EAXCop::RegainVisual() const
{
    if (GetMethodAddress(MW05::slot::EaxCopRegainVisual) !=
        GameMemory::Rebase(MW05::address::function::EaxCopRegainVisual) || !GameMemory::MatchesCode(
            MW05::address::function::EaxCopRegainVisual,
            MW05::profile::kExpectedEaxCopRegainVisualPrologue
        ))
    {
        return false;
    }
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*)>(MW05::address::function::EaxCopRegainVisual)(m_object);
    return true;
}

bool EAXCop::CanReportArrest() const
{
    return GetMethodAddress(MW05::slot::EaxCopReportArrest) == GameMemory::Rebase(
               MW05::address::function::EaxCopReportArrest
           ) && GameMemory::MatchesCode(
               MW05::address::function::EaxCopReportArrest,
               MW05::profile::kExpectedEaxCopReportArrest
           );
}

void EAXCop::ReportArrest() const
{
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*)>(MW05::address::function::EaxCopReportArrest)(m_object);
}

bool EAXCop::ExecuteStrategy() const
{
    using Profile = MW05::abi::SoundAI;
    if (GetMethodAddress(Profile::ExecuteStrategySlot) != GameMemory::Rebase(Profile::ExecuteStrategy) || !
        GameMemory::MatchesCode(Profile::ExecuteStrategy, Profile::ExecuteStrategySignature))
    {
        return false;
    }
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*)>(Profile::ExecuteStrategy)(m_object);
    return true;
}

bool EAXCop::AnnounceStrategy(int formation) const
{
    using Profile = MW05::abi::SoundAI;
    if (GetMethodAddress(Profile::AnnounceStrategySlot) != GameMemory::Rebase(Profile::AnnounceStrategy) || !
        GameMemory::MatchesCode(Profile::AnnounceStrategy, Profile::AnnounceStrategySignature))
    {
        return false;
    }
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*, int)>(Profile::AnnounceStrategy)(m_object, formation);
    return true;
}

void EAXCop::AttemptVehicleStop() const
{
    using Call = void(NFSMOD_THISCALL*)(void*);
    GameMemory::GetRebasedFunction<Call>(MW05::address::function::EaxCopAttemptVehicleStop)(m_object);
}

int EAXCop::GetVoiceId() const
{
    return MW05::GetField<int>(m_object, MW05::layout::EaxCopState);
}

void EAXCop::SetVoiceId(int state) const
{
    MW05::GetField<int>(m_object, MW05::layout::EaxCopState) = state;
}

void EAXCop::SetObservation(float distance, bool hasSight) const
{
    MW05::GetField<float>(m_object, MW05::layout::EaxCopDistance) = distance;
    MW05::GetField<bool>(m_object, MW05::layout::EaxCopActive) = true;
    MW05::GetField<bool>(m_object, MW05::layout::EaxCopHasSight) = hasSight;
}

bool EAXCop::HasSight() const
{
    return MW05::GetField<bool>(m_object, MW05::layout::EaxCopHasSight);
}

void EAXCop::SetSight(bool visible) const
{
    MW05::GetField<bool>(m_object, MW05::layout::EaxCopHasSight) = visible;
}

void EAXCop::SetActive(bool active) const
{
    MW05::GetField<bool>(m_object, MW05::layout::EaxCopActive) = active;
}
} // namespace NFSMODSDK::MW05
