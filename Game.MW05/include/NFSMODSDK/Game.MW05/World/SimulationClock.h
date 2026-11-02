#pragma once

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

    static constexpr std::size_t FrameSecondsOffset = 0x18u;
    static constexpr std::size_t ScaledFrameSecondsOffset = 0x1Cu;
    static constexpr std::size_t TimeScaleOffset = 0x24u;

    static constexpr std::size_t MinimumReadableSize = 0x28u;

    float GetFrameSeconds() const
    {
        return GetField<float>(this, FrameSecondsOffset);
    }

    float GetScaledFrameSeconds() const
    {
        return GetField<float>(this, ScaledFrameSecondsOffset);
    }

    float GetTimeScale() const
    {
        return GetField<float>(this, TimeScaleOffset);
    }
};
} // namespace NFSMODSDK::MW05
