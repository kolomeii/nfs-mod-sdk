#pragma once

#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class PhysicsVehicle
{
public:
    static constexpr std::size_t SimableOffset = 0x34u;

    static constexpr std::size_t MinimumReadableSize = 0x38u;

    native::ISimable*& GetSimable()
    {
        return GetField<native::ISimable*>(this, SimableOffset);
    }

    native::ISimable* GetSimable() const
    {
        return GetField<native::ISimable*>(this, SimableOffset);
    }
};
} // namespace NFSMODSDK::MW05
