#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::equipment_hud
{
// DigitalTachometer ctor 5D16F4 passes mask 1 and binds MAIN_TAC_GAUGE at
// 5D1755..5D176A. Minimap ctor 5D0354 passes mask 0x40000 to the same base.
inline constexpr std::uint64_t TachometerMask = 1;
inline constexpr std::uint64_t MinimapMask = 0x40000;
inline constexpr std::uint32_t TachometerGroup = 0xAB8A0643;
inline constexpr std::size_t WidgetPackage = 0x10;

namespace address
{
inline constexpr std::uintptr_t Update = 0x005C9140; // this, one stack argument; RET 4.
inline constexpr std::uintptr_t UpdateSlot = 0x00BF9DE0;
inline constexpr std::uintptr_t RequestInGameB = 0x005F6C77;
inline constexpr std::uintptr_t FindFEngObject = 0x00585830; // cdecl, native constructor call at 5D177B.
}
inline constexpr std::array<unsigned char, 7> UpdatePrefix{0x83,0xEC,0x20,0x55,0x56,0x8B,0xF1};
}
