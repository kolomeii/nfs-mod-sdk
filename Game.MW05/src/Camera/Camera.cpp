#include <NFSMODSDK/Game.MW05/Camera/Camera.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Pursuit/PursuitIntroAbi.h>

#include <cmath>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::PursuitCamera;

CameraAI CameraAI::GetPlayer()
{
    auto** listSlot = reinterpret_cast<native::CameraAI***>(GameMemory::Rebase(Profile::CameraList));
    auto* countSlot = reinterpret_cast<unsigned*>(GameMemory::Rebase(Profile::CameraCount));
    if (!GameMemory::IsReadable(listSlot) || !GameMemory::IsReadable(countSlot))
    {
        return CameraAI{};
    }
    const auto count = *countSlot;
    if (count > Profile::MaximumCameras || !GameMemory::IsReadable(*listSlot, count * sizeof(void*)))
    {
        return CameraAI{};
    }
    for (unsigned i = 0; i < count; ++i)
    {
        auto* camera = (*listSlot)[i];
        if (GameMemory::IsReadable(camera, Profile::Extent) && MW05::GetField<int>(camera, Profile::ViewId) ==
            Profile::PlayerViewId)
        {
            return CameraAI(camera);
        }
    }
    return CameraAI{};
}

bool CameraAI::IsValid() const
{
    return GameMemory::IsReadable(m_object, Profile::Extent);
}

bool CameraAI::IsImpactActive() const
{
    return IsValid() && MW05::GetField<float>(m_object, Profile::ImpactTime) > 0.0f;
}

bool CameraAI::IsTrackCopActive() const
{
    return IsValid() && MW05::GetField<float>(m_object, Profile::TrackCopTime) > 0.0f;
}

bool CameraAI::CanBeginImpact() const
{
    if (!IsValid() || IsImpactActive() || IsTrackCopActive())
    {
        return false;
    }
    // Native cinematic/replay gates in 471BF0.
    const auto* cinematic = reinterpret_cast<const int*>(GameMemory::Rebase(Profile::CinematicCount));
    const auto* replay = reinterpret_cast<void* const*>(GameMemory::Rebase(Profile::Replay));
    const auto* overrideCamera = reinterpret_cast<const unsigned char*>(GameMemory::Rebase(Profile::CameraOverride));
    return GameMemory::IsReadable(cinematic) && GameMemory::IsReadable(replay) && GameMemory::IsReadable(overrideCamera)
           && *cinematic <= 0 && !*replay && !*overrideCamera;
}

bool CameraAI::BeginImpact() const
{
    if (!CanBeginImpact() || !GameMemory::MatchesCode(Profile::BeginImpact, Profile::BeginImpactSignature))
    {
        return false;
    }
    // Native CameraAI owns the 2.5-second TrackCop action and slow motion.
    using Begin = void(NFSMOD_THISCALL*)(native::CameraAI*);
    GameMemory::GetRebasedFunction<Begin>(Profile::BeginImpact)(m_object);
    return true;
}

bool TrackCopCameraMover::FindCopPosition(Vector3* position) const
{
    // Original target of the verified call at 4754B5; thiscall, ret 4.
    using Find = bool(NFSMOD_THISCALL*)(native::TrackCopCameraMover*, Vector3*);
    return GameMemory::GetRebasedFunction<Find>(Profile::FindCopPosition)(m_object, position);
}

Vector3 TrackCopCameraMover::ConvertWorldToCameraPosition(const Vector3& position)
{
    // 475273..4752F3: world -> mover coordinates (z, -x, y).
    return {position.z, -position.x, position.y};
}

ScreenEffects ScreenEffects::Get()
{
    ScreenEffects effects;
    if (GameMemory::MatchesCode(Profile::GetScreenEffects, Profile::GetScreenEffectsSignature))
    {
        using GetEffects = void*(NFSMOD_CDECL*)();
        effects.m_object = GameMemory::GetRebasedFunction<GetEffects>(Profile::GetScreenEffects)();
    }
    return effects;
}

bool ScreenEffects::Flash(float seconds) const
{
    if (!m_object || !std::isfinite(seconds) || seconds <= 0.0f || !GameMemory::MatchesCode(
            Profile::ScreenFlash,
            Profile::ScreenFlashSignature
        ))
    {
        return false;
    }
    // ENISScreenFlash (623500) uses this singleton and thiscall(float).
    using FlashScreen = void(NFSMOD_THISCALL*)(void*, float);
    GameMemory::GetRebasedFunction<FlashScreen>(Profile::ScreenFlash)(m_object, seconds);
    return true;
}
} // namespace NFSMODSDK::MW05
