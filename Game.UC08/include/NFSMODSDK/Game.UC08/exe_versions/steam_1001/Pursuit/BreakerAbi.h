#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::breaker
{
// 630F74 and 636BBC hash "IconMarker" then enumerate the intrusive list.
// Callback 617D90 compares type +8 and reads position +10, +14, +18.
inline constexpr std::uintptr_t HashMarker = 0x004B3ED0;
inline constexpr std::uintptr_t EnumerateMarkers = 0x00824320;
inline constexpr std::array<NFSMODSDK::UC08::vehicle::EntrySignature, 3> EntrySignatures = {{
    {HashMarker, {0x8B, 0x54, 0x24, 0x04, 0x8A, 0x0A, 0x83, 0xC8, 0xFF}, 9},
    {EnumerateMarkers, {0x56, 0x8B, 0x35, 0x8C, 0x98, 0xD5, 0x00}, 7},
    {0x007BE227, {0xF3, 0x0F, 0x5C, 0x40, 0x14, 0xF3, 0x0F, 0x10, 0x48, 0x18}, 10},
}};
}
