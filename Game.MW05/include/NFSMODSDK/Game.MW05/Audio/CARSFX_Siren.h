#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>
#include <NFSMODSDK/Game.MW05/Audio/CARSFX_Component.h>
#include <NFSMODSDK/Game.MW05/Audio/SirenMixerControls.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioVoice.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class CARSFX_Container;

class CARSFX_Siren : public CARSFX_Component
{
public:
    static bool IsInstance(const CARSFX_Component* component);
    // Invoke the recovered native initialization slot after mixer assignment.
    bool Initialize();
    bool UpdateSound();

    static constexpr std::size_t Size = 0x40u;
    static constexpr int ComponentBit = 17;

    std::uint8_t& GetActive()
    {
        return GetNative()->mActive;
    }

    std::uint8_t GetActive() const
    {
        return GetNative()->mActive;
    }

    SirenMixerControls*& GetPrimaryMixer()
    {
        return GetNative()->mPrimaryMixer;
    }

    SirenMixerControls* GetPrimaryMixer() const
    {
        return GetNative()->mPrimaryMixer;
    }

    SirenMixerControls*& GetActiveMixer()
    {
        return GetNative()->mActiveMixer;
    }

    SirenMixerControls* GetActiveMixer() const
    {
        return GetNative()->mActiveMixer;
    }

    CARSFX_Container*& GetOwner()
    {
        return GetNative()->mOwner;
    }

    CARSFX_Container* GetOwner() const
    {
        return GetNative()->mOwner;
    }

    CARSFX_Container*& GetActiveOwner()
    {
        return GetNative()->mActiveOwner;
    }

    CARSFX_Container* GetActiveOwner() const
    {
        return GetNative()->mActiveOwner;
    }

    AudioVoice*& GetVoice()
    {
        return GetNative()->mVoice;
    }

    AudioVoice* GetVoice() const
    {
        return GetNative()->mVoice;
    }

    float& GetModeChangeTimer()
    {
        return GetNative()->mModeChangeTimer;
    }

    int& GetCachedMode()
    {
        return GetNative()->mCachedMode;
    }

    int GetCachedMode() const
    {
        return GetNative()->mCachedMode;
    }

    int& GetPreviousMode()
    {
        return GetNative()->mPreviousMode;
    }

private:
    native::CARSFX_Siren* GetNative()
    {
        return reinterpret_cast<native::CARSFX_Siren*>(this);
    }

    const native::CARSFX_Siren* GetNative() const
    {
        return reinterpret_cast<const native::CARSFX_Siren*>(this);
    }
};
} // namespace NFSMODSDK::MW05
