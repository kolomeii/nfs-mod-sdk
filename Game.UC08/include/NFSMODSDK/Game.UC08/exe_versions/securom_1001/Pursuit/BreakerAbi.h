#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::breaker
{
namespace address
{
inline constexpr std::uintptr_t EnumerateMarkers = 0x00824120;
inline constexpr std::uintptr_t HashMarker = 0x0064A220;
inline constexpr std::uintptr_t MarkerList = 0x00D6D5BC;
inline constexpr std::uintptr_t MarkerCoordinateConversion = 0x007BE237;
} // namespace address
namespace layout
{
inline constexpr std::size_t MarkerType = 0x08;
inline constexpr std::size_t MarkerPosition = 0x10;
inline constexpr std::size_t MarkerSize = 0x30;
inline constexpr std::size_t RaceSuspension = 0xA8;
inline constexpr std::size_t WheelsOnGround = 0x68;
inline constexpr unsigned CooldownState = 2;
inline constexpr unsigned MaximumMarkers = 16384;
} // namespace layout
inline constexpr char IconMarkerName[] = "IconMarker";
inline constexpr std::array<vehicle::EntrySignature, 3> EntrySignatures = {{
    {address::HashMarker, {0x8B, 0x54, 0x24, 0x04, 0x8A, 0x0A, 0x83, 0xC8, 0xFF}, 9},
    {address::EnumerateMarkers, {0x56, 0x8B, 0x35, 0xBC, 0xD5, 0xD6, 0x00}, 7},
    // Stock marker -> gameplay coordinates: {-marker.y, marker.z, marker.x}.
    {address::MarkerCoordinateConversion, {0xF3, 0x0F, 0x5C, 0x40, 0x14, 0xF3, 0x0F, 0x10, 0x48, 0x18}, 10},
}};
} // namespace NFSMODSDK::UC08::breaker
