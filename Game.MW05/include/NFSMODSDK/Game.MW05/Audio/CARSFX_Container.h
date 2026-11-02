#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>
#include <NFSMODSDK/Game.MW05/Audio/VehicleAudioState.h>
#include <NFSMODSDK/Game.MW05/Audio/CARSFX_Context.h>
#include <NFSMODSDK/Game.MW05/Audio/CARSFX_Component.h>
#include <NFSMODSDK/Game.MW05/Audio/CARSFX_Siren.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class CARSFX_Container
{
public:
    enum class SirenPreparationStatus
    {
        Existing,
        Created,
        InvalidState,
        UnsupportedMixers,
        UnsupportedFactory
    };

    // Local composition operation over recovered native calls, not an EA symbol.
    // A newly attached siren still requires mixer assignment and Initialize().
    SirenPreparationStatus PrepareSiren(CARSFX_Siren*& siren);
    // Local classification using the recovered context/state type fields.
    bool IsPlayerAudio() const;
    static constexpr std::size_t MinimumReadableSize = 0x44u;

    CARSFX_Context* GetContext() const
    {
        return GetNative()->mContext;
    }

    int GetChannel() const
    {
        return GetNative()->mChannel;
    }

    int GetOwnerType() const
    {
        return GetNative()->mOwnerType;
    }

    CARSFX_Component*& GetPrimaryComponents()
    {
        return GetNative()->mPrimaryComponents;
    }

    CARSFX_Component* GetPrimaryComponents() const
    {
        return GetNative()->mPrimaryComponents;
    }

    CARSFX_Component*& GetActiveComponents()
    {
        return GetNative()->mActiveComponents;
    }

    CARSFX_Component* GetActiveComponents() const
    {
        return GetNative()->mActiveComponents;
    }

    int& GetActiveComponentCount()
    {
        return GetNative()->mActiveComponentCount;
    }

    int GetActiveComponentCount() const
    {
        return GetNative()->mActiveComponentCount;
    }

    int GetPrimaryComponentCount() const
    {
        return GetNative()->mPrimaryComponentCount;
    }

    VehicleAudioState*& GetState()
    {
        return GetNative()->mState;
    }

    VehicleAudioState* GetState() const
    {
        return GetNative()->mState;
    }

    std::uint8_t GetActive() const
    {
        return GetNative()->mActive;
    }

    float GetAudioFrameSeconds() const
    {
        return GetNative()->mAudioFrameSeconds;
    }

private:
    native::CARSFX_Container* GetNative()
    {
        return reinterpret_cast<native::CARSFX_Container*>(this);
    }

    const native::CARSFX_Container* GetNative() const
    {
        return reinterpret_cast<const native::CARSFX_Container*>(this);
    }
};
} // namespace NFSMODSDK::MW05
