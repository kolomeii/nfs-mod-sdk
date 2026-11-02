#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>
#include <NFSMODSDK/Game.MW05/Physics/PhysicsVehicle.h>
#include <NFSMODSDK/Game.MW05/Audio/VehicleAudioState.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class ActiveVehicleAudioComponent
{
public:

    static constexpr std::size_t MinimumReadableSize = 0x18u;

    PhysicsVehicle* GetVehicle() const
    {
        return GetNative()->mVehicle;
    }

    VehicleAudioState* GetState() const
    {
        return GetNative()->mState;
    }

private:
    native::ActiveVehicleAudioComponent* GetNative()
    {
        return reinterpret_cast<native::ActiveVehicleAudioComponent*>(this);
    }

    const native::ActiveVehicleAudioComponent* GetNative() const
    {
        return reinterpret_cast<const native::ActiveVehicleAudioComponent*>(this);
    }
};
} // namespace NFSMODSDK::MW05
