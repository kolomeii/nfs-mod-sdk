#pragma once

#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05::native
{
// Partial layout: the game owns these objects, so never allocate or copy one.
struct IVehicle
{
    std::uint8_t m_unknown0[0x9C];
    std::uint32_t mGlareMask; // GlareOn (0x669360) ORs channels in; GlareOff (0x669380) clears them.
    std::uint8_t m_unknownA0[0x8];
    std::uint8_t mForceStopFlags; // ForceStopOn ORs native ForceStopType flags here.
};

static_assert(offsetof(IVehicle, mGlareMask) == 0x9C);
static_assert(offsetof(IVehicle, mForceStopFlags) == 0xA8);
} // namespace NFSMODSDK::MW05::native
