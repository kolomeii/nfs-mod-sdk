#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::gameplay
{
// Static entry anchors for the full Steam port. These are not patch sites or
// callable ABI contracts. Owner offset identifies the vtable's subobject.
struct VirtualAnchor
{
    const char* rttiName;
    std::uintptr_t vtable;
    std::size_t ownerOffset;
    std::size_t slot;
    std::uintptr_t entry;
    std::array<unsigned char, 8> prefix;
};

// Checks a byte argument; both exits use RET 4.
inline constexpr VirtualAnchor ClearPoliceSuppression{
    ".?AVAICopManager@@", 0x00BDB9DC, 0x40, 0x30, 0x00410F00,
    {0x80, 0x7C, 0x24, 0x04, 0x00, 0x56, 0x8B, 0xF1}};

// Secondary AICopManager entry adjusts its receiver by -0x40; exits with RET 0xC.
inline constexpr VirtualAnchor RequestRoadblock{
    ".?AVAICopManager@@", 0x00BDB9DC, 0x40, 0x60, 0x0043EA70,
    {0x8B, 0x44, 0x24, 0x04, 0x56, 0x8B, 0xF1, 0x50}};

// Native performance-menu selection, not the mod's equipment dispatch.
inline constexpr VirtualAnchor SelectPerformanceItem{
    ".?AVFEPerformanceStateManager@FE@@", 0x00BF21AC, 0x00, 0x98, 0x005BE800,
    {0x6A, 0xFF, 0x68, 0x38, 0xF7, 0xB9, 0x00, 0x64}};

// Secondary GRaceNowManager entry for engaging a nearby career event.
inline constexpr VirtualAnchor EngageCareerEvent{
    ".?AVGRaceNowManager@@", 0x00BFDC64, 0x40, 0x0C, 0x00621F80,
    {0x6A, 0xFF, 0x68, 0x96, 0x3F, 0xBA, 0x00, 0x64}};

// Native mission start-position accessor used by the interception path.
inline constexpr VirtualAnchor GetMissionStartPosition{
    ".?AVGMissionParameters@@", 0x00BFD724, 0x00, 0x54, 0x0063B180,
    {0x6A, 0xFF, 0x68, 0x38, 0x68, 0xB9, 0x00, 0x64}};
}
