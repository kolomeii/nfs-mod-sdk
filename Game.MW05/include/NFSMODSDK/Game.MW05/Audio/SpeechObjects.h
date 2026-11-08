#pragma once
#include <NFSMODSDK/Game.MW05/Audio/NativeSpeech.h>
#include <NFSMODSDK/Game.MW05/Audio/VehiclePaintDescription.h>
#include <NFSMODSDK/Game.MW05/Audio/PoliceSpeechSpec.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/SoundAIEnums.h>
#include <NFSMODSDK/Core/Vector3.h>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
using MW05::PoliceSpeechSpec;
class EAXCop;

using MW05::VehiclePaintDescription;

// Borrowed Speech::SoundAI primary and its secondary Sim::IActivity.
class SoundAI final
{
public:
    using VoiceActorPair = native::VoiceActorPair;

    bool ReadVoiceActors(VoiceActorPair** begin, VoiceActorPair** end) const;

    explicit SoundAI(native::SoundAI* object = nullptr) :
        m_object(object)
    {
    }

    static SoundAI CreateFromActivity(native::IActivity* activity);
    static bool IsSupportedActivity(native::IActivity* activity);
    bool IsValid() const;

    native::SoundAI* GetNativeObject() const
    {
        return IsValid() ? m_object : nullptr;
    }

    native::IActivity* GetActivity() const;
    // Caller validates all entrypoints before starting a registration transaction.
    void AddCop(native::IVehicle* vehicle) const;
    void RemoveCop(std::uint32_t actorId) const;
    bool MakeLeader(native::EAXCop* actor) const;
    bool ExchangeFreeVoice(EAXCop actor, int wantedId) const;
    // Field access requires IsValid() in the current native callback.
    native::SpeechDispatcher* GetDispatcher() const;
    native::EAXCop* GetLeader() const;
    native::EAXCop* GetLatestCop() const;
    native::IPursuit* GetPursuit() const;
    native::IPursuit* GetAiPursuit() const;
    native::StrategyFlow* GetStrategyFlow() const;
    native::RoadblockFlow* GetRoadblockFlow() const;
    native::SetupFlow* GetSetupFlow() const;
    std::uint32_t GetFlags() const;
    int GetFocus() const;
    int GetPursuitState() const;
    float GetNearestCopDistance() const;
    int GetCopObservationCount() const;
    float GetSpeedMph() const;
    void SetPursuit(native::IPursuit* pursuit) const;
    void SetPursuitState(int state) const;
    void SetFocus(int focus) const;
    void SetFlags(std::uint32_t flags) const;
    bool DescribeVehiclePaint(native::IVehicle* vehicle) const;
    void SetHeat(int heat) const;
    void SetSpeedMph(float speed) const;
    void SetPosition(const Vector3& position) const;
    void SetHeading(const Vector3& heading) const;
    void SetDirection(int direction) const;
    void SetStreet(int street) const;
    int GetDirection() const;
    int GetStreet() const;
    VehiclePaintDescription* GetPaintDescription() const;
    void* GetModelAttributes() const;

private:
    native::SoundAI* m_object;
};

class EAXCop final
{
public:
    explicit EAXCop(native::EAXCop* object) :
        m_object(object)
    {
    }

    bool IsValid() const;
    std::uintptr_t GetMethodAddress(std::size_t slot) const;
    bool SetupBullhorn() const;
    bool SupportsReport(const PoliceSpeechSpec& report) const;
    bool Report(const PoliceSpeechSpec& report, std::uint32_t argument, std::uint32_t secondArgument) const;
    bool ReportSpikeStripDeployment() const;
    bool ReportLocation() const;
    bool ReportManeuver(EPoliceSuspectManeuver maneuver) const;
    bool RegainVisual() const;
    bool CanReportArrest() const;
    void ReportArrest() const; // Requires CanReportArrest() before mutating actor state.
    bool ExecuteStrategy() const;
    bool AnnounceStrategy(int formation) const;
    // Requires a validated actor and AttemptVehicleStop entrypoint.
    void AttemptVehicleStop() const;
    int GetVoiceId() const;
    void SetVoiceId(int voiceId) const;
    void SetObservation(float distance, bool hasSight) const;
    bool HasSight() const;
    void SetSight(bool visible) const;
    void SetActive(bool active) const;

private:
    native::EAXCop* m_object;
};
} // namespace NFSMODSDK::MW05
