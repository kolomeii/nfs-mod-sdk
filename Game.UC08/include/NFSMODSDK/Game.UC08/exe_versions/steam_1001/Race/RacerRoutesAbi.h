#pragma once

#include <NFSMODSDK/Core/Vector3.h>
#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::racer
{
inline constexpr std::uintptr_t GoalFactories = 0x00D82684;
inline constexpr std::uintptr_t RacerFactory = 0x004488F0;
inline constexpr std::uintptr_t EvadeFactory = 0x00448CE0;
inline constexpr std::uintptr_t RacerGoal = 0x00BDDC4C;
inline constexpr std::uintptr_t EvadeGoal = 0x00BDDE28;
inline constexpr std::uintptr_t RaceAction = 0x00BDA9D4;
inline constexpr std::uintptr_t FleeAction = 0x00BDE0EC;
inline constexpr std::size_t Navigation = 0x38;
inline constexpr std::size_t Target = 0x11CC;
inline constexpr std::size_t HasDestination = 0x40;
inline constexpr std::uintptr_t ChooseRoadCall = 0x0089CDFF;
inline constexpr std::uintptr_t ChooseRoad = 0x0089B490;
inline constexpr std::array<unsigned char, 8> ChooseRoadPrefix = {0x83,0xEC,0x50,0x8B,0x44,0x24,0x60,0x53};
inline constexpr std::uintptr_t RandomDirection = 0x01339F78;
inline constexpr std::size_t EventFilter = 0x5A;
inline constexpr unsigned DirectionMode = 4;
inline constexpr unsigned Cooldown = 2;

inline constexpr std::uintptr_t RoadLoaded = 0x01339F00;
inline constexpr std::uintptr_t NodeCount = 0x01339F50;
inline constexpr std::uintptr_t EdgeCount = 0x01339F4C;
inline constexpr std::uintptr_t Nodes = 0x01339F84;
inline constexpr std::uintptr_t Edges = 0x01339F88;
inline constexpr unsigned Connector = 0x01;
inline constexpr unsigned ReverseBlocked = 0x40;
inline constexpr unsigned Restricted = 0x3000;
struct Node
{
    Vector3 position;
    std::uint32_t reserved;
    std::uint8_t degree, padding;
    std::uint16_t edges[7];
};
struct Edge
{
    std::uint16_t ends[2], length, group, id, flags;
    std::uint8_t reserved[10];
};
static_assert(sizeof(Node) == 32 && offsetof(Node, edges) == 18);
static_assert(sizeof(Edge) == 22 && offsetof(Edge, flags) == 10);

// The native minimap enumerates type 8 in render coordinates (z, -x, y).
inline constexpr std::uintptr_t Zones = 0x01318E70;
inline constexpr std::uintptr_t FindZone = 0x00824540;
inline constexpr std::array<unsigned char, 8> FindZonePrefix = {0x51,0x8B,0x44,0x24,0x0C,0x6B,0xC0,0x4C};
inline constexpr unsigned HidingSpot = 8;
inline constexpr std::size_t ZoneCenter = 0x04;
inline constexpr std::size_t ZoneHeight = 0x14;
}
