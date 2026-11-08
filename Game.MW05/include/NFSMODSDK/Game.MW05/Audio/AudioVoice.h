#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>
#include <NFSMODSDK/Game.MW05/Audio/SirenMixerControls.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
static_assert(sizeof(SirenMixerControls) == SirenMixerControls::Size);

class AudioVoice
{
public:

    static constexpr std::size_t Size = 0x28u;

    void* Handle() const
    {
        return GetNative()->mHandle;
    }

    std::uint32_t GetPrimaryControl() const
    {
        return GetNative()->mPrimaryControl;
    }

    std::int32_t GetPitch() const
    {
        return GetNative()->mPitch;
    }

    std::uint32_t GetSecondaryControl() const
    {
        return GetNative()->mSecondaryControl;
    }

    std::uint32_t GetDistanceAttenuation() const
    {
        return GetNative()->mDistanceAttenuation;
    }

    int GetSirenMode() const
    {
        return GetNative()->mSirenMode;
    }

    std::uint32_t GetEventId() const
    {
        return GetNative()->mEventId;
    }

    std::uint32_t GetReferenceLevel() const
    {
        return GetNative()->mReferenceLevel;
    }

    std::uint32_t GetAuxiliaryControl() const
    {
        return GetNative()->mAuxiliaryControl;
    }

private:
    native::AudioVoice* GetNative()
    {
        return reinterpret_cast<native::AudioVoice*>(this);
    }

    const native::AudioVoice* GetNative() const
    {
        return reinterpret_cast<const native::AudioVoice*>(this);
    }
};
} // namespace NFSMODSDK::MW05
