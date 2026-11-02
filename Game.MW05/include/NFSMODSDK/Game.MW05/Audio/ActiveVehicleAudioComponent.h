#pragma once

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
    static constexpr std::size_t VehicleOffset = 0x08u;
    static constexpr std::size_t StateOffset = 0x14u;

    static constexpr std::size_t MinimumReadableSize = 0x18u;

    PhysicsVehicle* GetVehicle() const
    {
        return GetField<PhysicsVehicle*>(this, VehicleOffset);
    }

    VehicleAudioState* GetState() const
    {
        return GetField<VehicleAudioState*>(this, StateOffset);
    }
};
} // namespace NFSMODSDK::MW05
