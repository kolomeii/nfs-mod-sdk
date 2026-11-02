#pragma once

#include <NFSMODSDK/Game.MW05/Types.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class PhysicsVehicle
{
public:
    static constexpr std::size_t SimableOffset = 0x34u;

    static constexpr std::size_t MinimumReadableSize = 0x38u;

    NFSMODSDK::MW05::ISimable*& GetSimable()
    {
        return GetField<NFSMODSDK::MW05::ISimable*>(this, SimableOffset);
    }

    NFSMODSDK::MW05::ISimable* GetSimable() const
    {
        return GetField<NFSMODSDK::MW05::ISimable*>(this, SimableOffset);
    }
};
} // namespace NFSMODSDK::MW05
