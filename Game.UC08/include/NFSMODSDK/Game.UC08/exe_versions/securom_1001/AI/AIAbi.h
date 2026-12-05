#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::ai
{
namespace address
{
inline constexpr std::uintptr_t ActionFactories = 0x00D96400;
inline constexpr std::uintptr_t GoalFactories = 0x00D96404;
inline constexpr std::uintptr_t Pool = 0x00DB90A0;
inline constexpr std::uintptr_t Allocate = 0x005F6300;
inline constexpr std::uintptr_t Free = 0x005F5AB0;
inline constexpr std::uintptr_t ConstructGoal = 0x0043B110;
inline constexpr std::uintptr_t ConstructRace = 0x00446BF0;
inline constexpr std::uintptr_t AddAction = 0x00441830;
inline constexpr std::uintptr_t ChooseAction = 0x00423A30;
inline constexpr std::uintptr_t GoalTable = 0x00BDC75C;
inline constexpr std::uintptr_t RaceTable = 0x00BDB9D4;
inline constexpr std::uintptr_t FleeTable = 0x00BDF0EC;
inline constexpr std::uintptr_t DeleteActionCall = 0x004239B7;
inline constexpr std::uintptr_t DeleteGoal = 0x0043B190;
inline constexpr std::uintptr_t GoalUpdate = 0x0040F300;
inline constexpr std::uintptr_t RaceDelete = 0x00421440;
inline constexpr std::uintptr_t RaceUpdate = 0x0043FB00;
inline constexpr std::uintptr_t RaceEnter = 0x00446E10;
inline constexpr std::uintptr_t RaceExit = 0x00405C00;
inline constexpr std::uintptr_t RaceViable = 0x00405B00;
inline constexpr std::uintptr_t FleeDelete = 0x00447560;
inline constexpr std::uintptr_t FleeUpdate = 0x00441020;
inline constexpr std::uintptr_t FleeEnter = 0x00447620;
inline constexpr std::uintptr_t RaceFactory = 0x0044BB10;
inline constexpr std::uintptr_t EvadeFactory = 0x00448D40;
} // namespace address
namespace layout
{
inline constexpr std::size_t GoalSize = 0x28;
inline constexpr std::size_t GoalDelete = 0;
inline constexpr std::size_t GoalChoose = 0x04;
inline constexpr std::size_t GoalUpdate = 0x08;
inline constexpr std::size_t RaceSize = 0xEC;
inline constexpr std::size_t GoalCurrent = 0x08;
inline constexpr std::size_t GoalOwner = 0x0C;
inline constexpr std::size_t GoalList = 0x10;
inline constexpr std::size_t GoalCount = 0x18;
inline constexpr std::size_t ListNext = 0;
inline constexpr std::size_t ListPrevious = 0x04;
inline constexpr std::size_t ListAction = 0x08;
inline constexpr unsigned ListNodeSize = 0x0C;
inline constexpr std::size_t ActionOwner = 0x28;
inline constexpr std::size_t ActionVehicle = 0x2C;
inline constexpr std::size_t ActionAI = 0x30;
inline constexpr std::size_t ActionHash = 0x34;
inline constexpr std::size_t ActionPriority = 0x3C;
inline constexpr std::size_t ActionDelete = 0x04;
inline constexpr std::size_t ActionUpdate = 0x08;
inline constexpr std::size_t ActionDone = 0x0C;
inline constexpr std::size_t ActionEnter = 0x10;
inline constexpr std::size_t ActionExit = 0x14;
inline constexpr std::size_t ActionViable = 0x18;
inline constexpr std::size_t RaceSlots = 18;
inline constexpr unsigned MaximumActions = 128;
inline constexpr unsigned MaximumFactories = 4096;
} // namespace layout
// Disk-file evidence: tools/capture_uc_ai_extension.py. Protected entrypoints
// remain native calls; no copied constructor/update/destructor implementation.
inline constexpr std::array<vehicle::EntrySignature, 7> EntrySignatures = {{
    {address::Allocate, {0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C, 0xFF, 0x25, 0xC8, 0x90}, 10},
    {address::Free, {0x8B, 0x44, 0x24, 0x08, 0xE9, 0xE2, 0x9B, 0xEC, 0xFF}, 9},
    {address::ConstructGoal, {0x6A, 0xFF, 0xE9, 0x8F, 0x87, 0x02, 0x00}, 7},
    {address::ConstructRace, {0x6A, 0xFF, 0x68, 0x68, 0x34, 0xB9, 0x00}, 7},
    {address::AddAction, {0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x4C, 0x24, 0x0C}, 8},
    {address::ChooseAction, {0x83, 0xEC, 0x08, 0x0F, 0x57, 0xC0, 0x53, 0x55}, 8},
    {address::DeleteActionCall, {0x8B, 0x01, 0x8B, 0x50, 0x04, 0x6A, 0x01, 0xFF, 0xD2}, 9},
}};
} // namespace NFSMODSDK::UC08::ai
