#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class CARSFX_Context
{
public:
    static constexpr std::size_t MinimumReadableSize = 0x10u;

    int GetOwnerType() const
    {
        return GetNative()->mOwnerType;
    }

private:
    native::CARSFX_Context* GetNative()
    {
        return reinterpret_cast<native::CARSFX_Context*>(this);
    }

    const native::CARSFX_Context* GetNative() const
    {
        return reinterpret_cast<const native::CARSFX_Context*>(this);
    }
};
} // namespace NFSMODSDK::MW05
