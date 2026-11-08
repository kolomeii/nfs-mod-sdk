#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class PhysicsVehicle
{
public:

    static constexpr std::size_t MinimumReadableSize = 0x38u;

    native::ISimable*& GetSimable()
    {
        return GetNative()->mSimable;
    }

    native::ISimable* GetSimable() const
    {
        return GetNative()->mSimable;
    }

private:
    native::PhysicsVehicle* GetNative()
    {
        return reinterpret_cast<native::PhysicsVehicle*>(this);
    }

    const native::PhysicsVehicle* GetNative() const
    {
        return reinterpret_cast<const native::PhysicsVehicle*>(this);
    }
};
} // namespace NFSMODSDK::MW05
