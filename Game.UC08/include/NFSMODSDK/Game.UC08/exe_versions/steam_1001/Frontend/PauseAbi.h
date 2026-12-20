#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::pause
{
// ECX is FEMainMenu; two stack arguments (list, flag), RET 8.
// The game copies the input nodes before the caller destroys the source list.
inline constexpr std::uintptr_t SetMenuTree = 0x0056F520;
// Only FEPauseStateManager and its options page should see the patrol event type.
// Returning from GPS bypasses DAL and asks BuildMenuTree for the saved root directly.
inline constexpr std::uintptr_t ReadRootEventType = 0x00597F74;
inline constexpr std::uintptr_t ReadOptionsEventType = 0x00598345;
inline constexpr std::uintptr_t ReadEventPauseType = 0x005A448F;
inline constexpr std::uintptr_t RestorePauseTree = 0x005B0B3B;
inline constexpr std::uintptr_t BuildMenuTree = 0x00597340;
inline constexpr std::uintptr_t PublishFreeRoam = 0x00598135;
inline constexpr std::uintptr_t PublishEvent = 0x005A4557;
inline constexpr std::uintptr_t PublishRestored = 0x005B0B4B;
inline constexpr std::uintptr_t TreeNodeVtable = 0x00BEBE4C;

// FEPauseStateManager primary vtable; selection takes three stack arguments.
inline constexpr std::uintptr_t ManagerVtable = 0x00BEF0CC;
// APT OnEnterComplete dispatches to the active controller through 552440.
inline constexpr std::size_t EnterCompleteSlot = 0x58;
inline constexpr std::uintptr_t EnterComplete = 0x00563CA0;
inline constexpr std::array<unsigned char, 8> EnterCompletePrefix = {0x56,0x8B,0xF1,0xC6,0x46,0x5C,0x01,0x8B};
// OnScreenConstructed increments this count, OnScreenDestructing decrements it.
// The native Cars transition queues LEAVE only while a screen is present.
inline constexpr std::size_t ScreenCount = 0x28;
inline constexpr std::size_t Entered = 0x5C;
inline constexpr std::size_t CloseOnEnter = 0x5D;
// FEPauseStateManager::Initialize publishes the root menu and restores its saved selection last.
inline constexpr std::uintptr_t InitializeSlot = ManagerVtable + 0x34;
inline constexpr std::uintptr_t Initialize = 0x005A43B0;
inline constexpr std::array<unsigned char, 8> InitializePrefix = {0x6A,0xFF,0x68,0xC0,0xEC,0xB9,0x00,0x64};
inline constexpr std::uintptr_t FrameSlot = ManagerVtable + 0x8C;
inline constexpr std::uintptr_t Frame = 0x00598170;
inline constexpr std::uintptr_t CurrentPause = 0x00D99384;
inline constexpr std::uintptr_t PendingChild = 0x00D99380;
// Records the history entry and routes the command through SelectionSlot.
inline constexpr std::uintptr_t DispatchSelection = 0x00563BE0;
inline constexpr std::array<unsigned char, 8> FramePrefix = {0x56,0x8B,0xF1,0x83,0x7E,0x04,0x06,0x57};
inline constexpr std::array<unsigned char, 8> DispatchSelectionPrefix = {0x56,0x8B,0xF1,0x8B,0x46,0x34,0x85,0xC0};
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
inline constexpr std::uintptr_t ShowPreviousRowCall = 0x005B761D;
inline constexpr std::uintptr_t ShowDeltaRowCall = 0x005B7637;
// FEPostRaceStateManager pushes a mode-1 skills child on Resume. Slot 0x50
// handles its return and continues into the original post-race flow.
inline constexpr std::uintptr_t PostRaceVtable = 0x00BF0E2C;
inline constexpr std::uintptr_t DestroyPostRace = 0x0058ACC0;
inline constexpr std::size_t ResumePostRaceSlot = 0x50;
inline constexpr std::uintptr_t ResumePostRace = 0x0059B1F0;
inline constexpr std::uintptr_t PushSkillsCall = 0x005A6DE5;
inline constexpr std::uintptr_t PushPostRaceChild = 0x00586F10;
inline constexpr std::uintptr_t DriverStats = 0x00D9B940;
inline constexpr std::size_t FirstPerformanceBoost = 0x4C;
inline constexpr std::uintptr_t SnapshotSkills = 0x00519200;
inline constexpr std::uintptr_t SnapshotSkillsCall = 0x005B764A;
// In the successful path of the driver attribute lookup, ESI is the
// performance row and [ECX+0x24] points to the caller's three-float result.
// The stock lookup writes result[2] before releasing its temporary attribute.
inline constexpr std::uintptr_t FinishBoostCall = 0x00859620;
inline constexpr std::uintptr_t ReleaseBoost = 0x00468820;
inline constexpr std::uintptr_t BoostAccess = 0x00859600;
inline constexpr std::array<unsigned char, 32> BoostAccessPrefix = {
    0xA1,0x40,0xB9,0xD9,0x00,0x8B,0x4C,0x24,0x30,0xF3,0x0F,0x10,0x44,0xB0,0x4C,
    0xF3,0x0F,0x11,0x41,0x08,0x8D,0x4C,0x24,0x0C,0xC7,0x44,0x24,0x24,0xFF,0xFF,0xFF,0xFF};
inline constexpr std::uintptr_t ShowSkillRow = 0x005AB7C0;
inline constexpr std::size_t SkillsMovie = 0x84;
inline constexpr std::uintptr_t ConvertAptText = 0x005718D0;
inline constexpr std::uintptr_t LookupAptLabelCall = 0x0082F8DB;
inline constexpr std::array<unsigned char, 9> ShowSkillRowPrefix = {0x55,0x8B,0xEC,0x83,0xE4,0xC0,0x83,0xEC,0x74};
inline constexpr std::array<unsigned char, 8> ConvertAptTextPrefix = {0x56,0x57,0x8B,0x7C,0x24,0x10,0x33,0xC9};
inline constexpr std::array<unsigned char, 7> RowArguments = {0x6A,0x00,0x6A,0x00,0x57,0x8B,0xCE};
}
