#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class VehicleAudioState
{
public:

    static constexpr std::size_t MinimumReadableSize = 0x22Eu;

    int& GetSirenMode()
    {
        return GetNative()->mSirenMode;
    }

    int GetSirenMode() const
    {
        return GetNative()->mSirenMode;
    }

    int GetType() const
    {
        return GetNative()->mType;
    }

    std::uint8_t GetEnabled() const
    {
        return GetNative()->mEnabled;
    }

private:
    native::VehicleAudioState* GetNative()
    {
        return reinterpret_cast<native::VehicleAudioState*>(this);
    }

    const native::VehicleAudioState* GetNative() const
    {
        return reinterpret_cast<const native::VehicleAudioState*>(this);
    }
};
} // namespace NFSMODSDK::MW05
