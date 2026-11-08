#pragma once

#include <NFSMODSDK/Game.UC08/Pursuit/PolicePursuitAbi.h>

namespace NFSMODSDK::UC08::racer_tactics
{
namespace address
{
inline constexpr std::uintptr_t EvadeAddFleeCall = 0x004458AC;
inline constexpr std::uintptr_t RacerGoalVtable = 0x00BDEC4C;
inline constexpr std::uintptr_t EvadeGoalVtable = 0x00BDEE28;
inline constexpr std::uintptr_t FleeActionVtable = 0x00BDF0EC;
inline constexpr std::uintptr_t ChooseAction = 0x00423A30;
inline constexpr std::uintptr_t UpdateGoal = 0x0040F300;
inline constexpr std::uintptr_t FleeUpdate = 0x00441020;
inline constexpr std::uintptr_t FleeEnter = 0x00447620;
inline constexpr std::uintptr_t GoalFactories = 0x00D96404;
inline constexpr std::uintptr_t RacerGoalFactory = 0x00448950;
inline constexpr std::uintptr_t EvadeGoalFactory = 0x00448D40;
// Shared native racer/navigation contracts used by the route adapter.
inline constexpr std::uintptr_t RacerAIVtable = 0x00BDD38C;
inline constexpr std::uintptr_t RacecarAIVtable = 0x00BDD6DC;
inline constexpr std::uintptr_t NativeNavGetter = 0x00401AE0;
inline constexpr std::uintptr_t GetUnstuckActionVtable = 0x00BDC1F4;
inline constexpr std::uintptr_t GetUnstuckViability = 0x004131C0;
inline constexpr std::uintptr_t ActivateReverse = 0x0040B0F0;
inline constexpr std::uintptr_t IsReversing = 0x004421B0;
inline constexpr std::uintptr_t ResetNav = 0x00425B00;
inline constexpr std::uintptr_t RecoveryWorldState = 0x00DFAB48;
} // namespace address
namespace layout
{
inline constexpr std::size_t GoalSimable = 0x0C;
inline constexpr std::size_t GoalCurrentAction = 0x08;
inline constexpr std::size_t AINav = 0x60;
inline constexpr std::size_t AICurrentGoalHash = 0x1200;
inline constexpr std::size_t GoalChoose = 0x04;
inline constexpr std::size_t GoalUpdate = 0x08;
inline constexpr std::size_t ActionUpdate = 0x08;
inline constexpr std::size_t ActionEnter = 0x10;
inline constexpr std::size_t ActionViability = 0x18;
inline constexpr std::size_t ActionSimable = 0x28;
inline constexpr std::size_t ActionVehicle = 0x2C;
inline constexpr std::size_t ActionAI = 0x30;
inline constexpr std::size_t RecoveryAccumulator = 0x4C;
inline constexpr std::size_t RecoveryInput = 0x50;
inline constexpr std::size_t AIActivateReverse = 0x0C;
inline constexpr std::size_t AIIsReversing = 0x10;
inline constexpr std::size_t AIResetNav = 0x70;
inline constexpr std::size_t RecoveryWorldElapsed = 0x90;
inline constexpr std::size_t FactoryFunction = 0x04;
inline constexpr std::size_t FactoryNext = 0x08;
inline constexpr unsigned MaximumFactories = 4096;
} // namespace layout
inline constexpr char RacerGoalName[] = "AIGoalRacer";
inline constexpr char EvadeGoalName[] = "AIGoalEvade";
// Mod policy: shorten only a police obstruction; the native reverse action,
// duration, driving controller and arrest timer retain their ordinary rules.
inline constexpr float PoliceBlockSeconds = 0.6f;
inline constexpr float PoliceBlockMovement = 0.5f;
inline constexpr float PoliceBlockForwardRange = 7.0f;
inline constexpr float PoliceBlockHalfWidth = 2.5f;
inline constexpr float PoliceBlockHeight = 2.5f;
inline constexpr float RecoverySampleGap = 1.0f;
inline constexpr float NativeReverseSeconds = 2.0f;
inline constexpr float NativeRecoveryWorldDelay = 2.5f;
inline constexpr std::array<vehicle::EntrySignature, 10> EntrySignatures = {{
    {address::EvadeAddFleeCall, {0xE8, 0x7F, 0xBF, 0xFF, 0xFF}, 5},
    {address::ChooseAction, {0x83, 0xEC, 0x08, 0x0F, 0x57, 0xC0, 0x53, 0x55}, 8},
    {address::UpdateGoal, {0xD9, 0x44, 0x24, 0x04, 0x56, 0x8B, 0xF1}, 7},
    {address::FleeUpdate, {0x83, 0xEC, 0x14, 0xD9, 0x44, 0x24, 0x18, 0x56, 0x8B, 0xF1}, 10},
    {address::FleeEnter, {0xD9, 0x44, 0x24, 0x04, 0x56, 0x51, 0xD9, 0x1C, 0x24, 0x8B, 0xF1}, 11},
    {address::NativeNavGetter, {0x8B, 0x41, 0x38, 0xC3}, 4},
    {address::GetUnstuckViability, {0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x2C, 0x00}, 10},
    {address::ActivateReverse, {0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0x2C, 0x13, 0x00, 0x00}, 9},
    {address::IsReversing, {0xF3, 0x0F, 0x10, 0x81, 0xC0, 0x11, 0x00, 0x00}, 8},
    {address::ResetNav, {0x83, 0xEC, 0x14, 0x83, 0x7C, 0x24, 0x18, 0x00}, 8},
}};
} // namespace NFSMODSDK::UC08::racer_tactics
