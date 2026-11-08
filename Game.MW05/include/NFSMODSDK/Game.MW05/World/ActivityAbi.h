#pragma once

#include <cstddef>
#include <cstdint>

#include <NFSMODSDK/Core/CallingConventions.h>
#include <NFSMODSDK/Game.MW05/Forward.h>

namespace NFSMODSDK::MW05::native
{
struct GActivity;
}

namespace NFSMODSDK::MW05
{
// Opaque native identity. The complete native::GActivity layout/vtable is not recovered.

namespace activity
{
// 5E29E0: this is a pointer to a gameplay key, not a native::GActivity object.
using Resolve = native::GActivity*(NFSMOD_THISCALL*)(const std::uint32_t*);
// Game functions, not native native::GActivity member functions: activity is on stack.
using NotifyRacePlacement = void(NFSMOD_CDECL*)(native::GActivity*, native::ISimable*, int);
using NotifyFinished = void(NFSMOD_CDECL*)(native::GActivity*);

inline constexpr std::size_t MinimumReadableSize = 0x0Cu;
inline constexpr std::uint8_t ResolveSignature[] = {
    0x8B,
    0x01,
    0x8B,
    0x0D,
    0x0C,
    0xE0,
    0x91,
    0x00,
    0x50,
    0xE8,
    0x42,
    0xAF,
    0xFF,
    0xFF
};
inline constexpr std::uint8_t NotifyRacePlacementSignature[] = {
    0x83,
    0xEC,
    0x20,
    0x8B,
    0x54,
    0x24,
    0x24,
    0x51,
    0x8B,
    0x4C,
    0x24,
    0x30,
    0x8B,
    0xC4
};
inline constexpr std::uint8_t NotifyFinishedSignature[] = {
    0x83,
    0xEC,
    0x18,
    0x51,
    0x8B,
    0xC4,
    0x89,
    0x64,
    0x24,
    0x04,
    0x51,
    0xC7,
    0x00,
    0xBF,
    0x0D,
    0xD6,
    0x20
};
} // namespace activity
} // namespace NFSMODSDK::MW05
