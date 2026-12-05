#pragma once

#include <NFSMODSDK/Game.UC08/Race/RacerTacticsAbi.h>

namespace NFSMODSDK::UC08::racer_routes
{
namespace address
{
inline constexpr std::uintptr_t RacerGoalVtable = 0x00BDEC4C;
inline constexpr std::uintptr_t RaceActionVtable = 0x00BDB9D4;
inline constexpr std::uintptr_t TargetGetter = 0x004421D0;
inline constexpr std::uintptr_t SetDestination = 0x00416FE0;
inline constexpr std::uintptr_t ResetDestination = 0x004088A0;
inline constexpr std::uintptr_t ClearPath = 0x00894550;
inline constexpr std::uintptr_t RoadLoader = 0x008A7A00;
inline constexpr std::uintptr_t RoadLoaded = 0x0134DD00;
inline constexpr std::uintptr_t RoadNodeCount = 0x0134DD50;
inline constexpr std::uintptr_t RoadEdgeCount = 0x0134DD4C;
inline constexpr std::uintptr_t RoadNodes = 0x0134DD84;
inline constexpr std::uintptr_t RoadEdges = 0x0134DD88;
inline constexpr std::uintptr_t SetDriveAim = 0x004027C0;
inline constexpr std::uintptr_t SetDesiredSpeed = 0x0061CED0;
} // namespace address
namespace layout
{
inline constexpr std::size_t AITarget = 0x88;
inline constexpr std::size_t AISetDriveAim = 0x48;
inline constexpr std::size_t AISetDesiredSpeed = 0x40;
inline constexpr std::size_t AIDriveAim = 0x54;
inline constexpr std::size_t AIDesiredSpeed = 0x50;
inline constexpr std::size_t AICurrentGoal = 0x11F0;
inline constexpr std::size_t AICurrentGoalHash = 0x1200;
inline constexpr std::size_t NavMode = 0x74;
inline constexpr std::size_t NavDirection = 0x8C;
inline constexpr std::size_t NavEdge = 0x8E;
inline constexpr unsigned DestinationMode = 5;
inline constexpr std::size_t TargetPoint = 0x10;
inline constexpr std::size_t TargetHeading = 0x20;
inline constexpr std::size_t TargetDestination = 0x40;
inline constexpr std::size_t TargetReadableSize = 0x44;
inline constexpr std::size_t RoadNodeSize = 0x20;
inline constexpr std::size_t RoadNodePosition = 0;
inline constexpr std::size_t RoadNodeEdgeCount = 0x10;
inline constexpr std::size_t RoadNodeEdges = 0x12;
inline constexpr std::size_t RoadEdgeSize = 0x16;
inline constexpr std::size_t RoadEdgeNodes = 0;
inline constexpr unsigned MaximumNodeEdges = 7;
// Resource counts and road identifiers are unsigned 16-bit values.
inline constexpr unsigned MaximumRoadCount = 0xFFFF;
} // namespace layout
inline constexpr char RacerGoalName[] = "AIGoalRacer";
inline constexpr std::array<vehicle::EntrySignature, 7> EntrySignatures = {{
    {address::SetDesiredSpeed, {0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04, 0xF3, 0x0F, 0x11, 0x41, 0x50}, 11},
    {address::SetDriveAim, {0x83, 0xEC, 0x0C, 0x8B, 0x44, 0x24, 0x10, 0xF3, 0x0F, 0x7E, 0x00, 0x56}, 12},
    {address::TargetGetter, {0x8B, 0x81, 0xCC, 0x11, 0x00, 0x00, 0xC3}, 7},
    {address::SetDestination, {0x33, 0xC0, 0x88, 0x41, 0x2C, 0x88, 0x41, 0x40, 0x89, 0x41, 0x1C}, 11},
    {address::ResetDestination, {0x33, 0xC0, 0x88, 0x41, 0x2C, 0x88, 0x41, 0x40, 0x89, 0x41, 0x1C}, 11},
    {address::ClearPath, {0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0x74, 0xDD, 0x34, 0x01}, 9},
    {address::RoadLoader, {0x53, 0x33, 0xDB, 0x39, 0x1D, 0x7C, 0xDD, 0x34, 0x01}, 9},
}};
} // namespace NFSMODSDK::UC08::racer_routes
