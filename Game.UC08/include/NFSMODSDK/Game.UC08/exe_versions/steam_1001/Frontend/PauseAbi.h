#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::pause
{
// ECX is FEMainMenu; two stack arguments (list, flag), RET 8.
// The game copies the input nodes before the caller destroys the source list.
inline constexpr std::uintptr_t SetMenuTree = 0x0056F520;
inline constexpr std::uintptr_t PublishFreeRoam = 0x00598135;
inline constexpr std::uintptr_t PublishEvent = 0x005A4557;
inline constexpr std::uintptr_t PublishRestored = 0x005B0B4B;
inline constexpr std::uintptr_t TreeNodeVtable = 0x00BEBE4C;

// FEPauseStateManager primary vtable; selection takes three stack arguments.
inline constexpr std::uintptr_t ManagerVtable = 0x00BEF0CC;
inline constexpr std::size_t SelectionSlot = 0x98;
inline constexpr std::uintptr_t Select = 0x005B0690;
inline constexpr std::size_t TreeId = 0x54; // 598110h stores the selected tree before publication.

inline constexpr std::array<unsigned char, 7> SetMenuTreePrefix = {0x6A, 0xFF, 0x68, 0xF8, 0xB8, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> SelectPrefix = {0x6A, 0xFF, 0x68, 0xC7, 0xF0, 0xB9, 0x00};

// FEDriverSkillsStateManager, created by the pause command only. The post-race
// variant uses two different loops to display the original levels and deltas.
inline constexpr std::uintptr_t DriverSkillsAction = 0x005B0875;
inline constexpr std::uintptr_t CreateSkillsCall = 0x005B0878;
inline constexpr std::uintptr_t CreateSkills = 0x00590150;
inline constexpr std::uintptr_t PushChild = 0x00563B10;
inline constexpr std::uintptr_t GaragePushCall = 0x0059F8EC;
inline constexpr unsigned CarsGarageState = 2; // 59F8D7, resume at the cars root after pop.
inline constexpr std::uintptr_t SkillsManagerVtable = 0x00BF2304;
inline constexpr std::uintptr_t DestroySkills = 0x00590180;
inline constexpr std::uintptr_t ShowSkills = 0x005B7570;
inline constexpr std::size_t ShowSkillsSlot = 0x58;
inline constexpr std::uintptr_t ShowSkillRowCall = 0x005B7607;
inline constexpr std::uintptr_t ShowSkillRow = 0x005AB7C0;
inline constexpr std::size_t SkillsMovie = 0x84;
inline constexpr std::uintptr_t ConvertAptText = 0x005718D0;
inline constexpr std::uintptr_t LookupAptLabelCall = 0x0082F8DB;
inline constexpr std::array<unsigned char, 9> ShowSkillRowPrefix = {0x55,0x8B,0xEC,0x83,0xE4,0xC0,0x83,0xEC,0x74};
inline constexpr std::array<unsigned char, 8> ConvertAptTextPrefix = {0x56,0x57,0x8B,0x7C,0x24,0x10,0x33,0xC9};
inline constexpr std::array<unsigned char, 7> RowArguments = {0x6A,0x00,0x6A,0x00,0x57,0x8B,0xCE};
}
