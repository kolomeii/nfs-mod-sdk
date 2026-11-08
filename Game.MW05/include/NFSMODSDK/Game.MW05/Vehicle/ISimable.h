#pragma once

#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05::native
{
// Partial layout: the game owns these objects, so never allocate or copy one.
struct ISimable
{
    std::uint8_t m_unknown0[0x8];
    std::uint32_t mHandle; // Native serial registered by the constructor through 0x679720.
    std::uint8_t m_unknownC[0x10];
    std::uint8_t mKilled; // Set by Kill (0x6851D0), which also queues the owner for removal.
};

static_assert(offsetof(ISimable, mHandle) == 0x8);
static_assert(offsetof(ISimable, mKilled) == 0x1C);
} // namespace NFSMODSDK::MW05::native
