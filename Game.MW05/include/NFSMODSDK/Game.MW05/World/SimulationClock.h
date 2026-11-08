#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class SimulationClock
{
public:
    // Borrowed current clock; resolve again after world transitions.
    static SimulationClock* Get();

    static constexpr std::size_t MinimumReadableSize = 0x28u;

    float GetFrameSeconds() const
    {
        return GetNative()->mFrameSeconds;
    }

    float GetScaledFrameSeconds() const
    {
        return GetNative()->mScaledFrameSeconds;
    }

    float GetTimeScale() const
    {
        return GetNative()->mTimeScale;
    }

private:
    native::SimulationClock* GetNative()
    {
        return reinterpret_cast<native::SimulationClock*>(this);
    }

    const native::SimulationClock* GetNative() const
    {
        return reinterpret_cast<const native::SimulationClock*>(this);
    }
};
} // namespace NFSMODSDK::MW05
