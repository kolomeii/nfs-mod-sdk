#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>
#include <NFSMODSDK/Game.MW05/Audio/VehicleAudioState.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class VehicleAudioSnapshot
{
public:

    static constexpr std::size_t MinimumReadableSize = 0x30u;

    // Written by the native vehicle update at 0x0069467F and later copied
    // into VehicleAudioState::SirenMode by the frame commit at 0x004B181F.
    int& GetSirenMode()
    {
        return GetNative()->mSirenMode;
    }

    int GetSirenMode() const
    {
        return GetNative()->mSirenMode;
    }

private:
    native::VehicleAudioSnapshot* GetNative()
    {
        return reinterpret_cast<native::VehicleAudioSnapshot*>(this);
    }

    const native::VehicleAudioSnapshot* GetNative() const
    {
        return reinterpret_cast<const native::VehicleAudioSnapshot*>(this);
    }
};
} // namespace NFSMODSDK::MW05
