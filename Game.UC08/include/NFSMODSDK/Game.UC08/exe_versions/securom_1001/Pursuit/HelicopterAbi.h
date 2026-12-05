#pragma once

#include <NFSMODSDK/Game.UC08/Pursuit/PursuitAbi.h>

#include <array>
#include <cstddef>
#include <cstdint>

// AIVehicleHelicopter target assignment. Evidence: disassembly/records/pursuit-seeds.md
// (target route matrix) and records/pursuit-helicopter.md.
namespace NFSMODSDK::UC08::helicopter
{
namespace address
{
// AIVehicleHelicopter primary vtable 0x00BDE5DC, slot +0x28: per-frame update.
inline constexpr std::uintptr_t Update = 0x00433EA0;
// Inside Update: EDI = LocalPlayer[0]->GetSimable(), ESI = this + VehicleAIInterface,
// ECX = IVehicleAI::GetTarget(); then AITarget::Set(EDI) (thiscall, one argument, callee cleanup).
inline constexpr std::uintptr_t AssignPlayerTargetSequence = 0x00433EE7;
inline constexpr std::uintptr_t AssignPlayerTargetCall = 0x00433EFC;
// IVehicleAI interface vtable of AIVehicleHelicopter (shared slots with racecar AI).
inline constexpr std::uintptr_t VehicleAIVtable = 0x00BDE40C;
// IVehicleAI::GetPursuit (slot world::layout::AIPursuit): mov eax,[ecx+11F4h]; ret.
inline constexpr std::uintptr_t GetPursuit = 0x00442370;
// Helicopter actions (RTTI AIActionHeliPursuit / AIActionHeliPatrol). Their target method
// (slot ActionTargetSlot, shared body ActionTarget) returns LocalPlayer[0]->GetSimable()->vslot 4C;
// the pursuit action's update stores it as its target (0x0042FC5C).
inline constexpr std::uintptr_t PursuitActionVtable = 0x00BDAC0C;
inline constexpr std::uintptr_t PatrolActionVtable = 0x00BDC2E8;
inline constexpr std::uintptr_t ActionTarget = 0x0042F910;
// Pursuit action, chase state (0x0042FAE0, thiscall action, no stack arguments): steers towards
// LocalPlayer[0]'s vehicle (0x0042FB61..0x0042FB72). Called from the update's state switch.
inline constexpr std::uintptr_t ChaseState = 0x0042FAE0;
inline constexpr std::uintptr_t ChaseStateCallSequence = 0x0042FCC0; // mov ecx, esi; call ChaseState
inline constexpr std::uintptr_t ChaseStateCall = 0x0042FCC2;
inline constexpr std::uintptr_t ChaseStatePlayerList = 0x0042FB61; // mov ecx, [LocalPlayers]
inline constexpr std::uintptr_t ChaseStatePlayerListOperand = 0x0042FB63;
} // namespace address

namespace layout
{
inline constexpr std::size_t VehicleAIInterface = 0x44; // IVehicleAI inside AIVehicleHelicopter
inline constexpr std::size_t ActionTargetSlot = 0x30;
// IVehicle of the action's helicopter: constructor 0x0042FA86..0x0042FA96 queries VehicleInterfaceKey.
inline constexpr std::size_t ActionVehicle = 0x48;
inline constexpr std::size_t PlayerGetSimableSlot = 0x04; // LocalPlayer vslot used by both sites
inline constexpr std::size_t SimableActionTargetSlot = 0x4C; // ISimable vslot the target method returns
} // namespace layout

// 0x00433EE7..0x00433F01: whole instructions up to and including the AITarget::Set call.
inline constexpr std::array<unsigned char, 26> AssignPlayerTargetSignature = {
    0x8B, 0x53, 0x44, 0x8D, 0x73, 0x44, 0x8B, 0xF8, 0x8B, 0x82, 0x88, 0x00, 0x00,
    0x00, 0x57, 0x8B, 0xCE, 0xFF, 0xD0, 0x8B, 0xC8, 0xE8, 0x0F, 0x30, 0xFE, 0xFF};
// 0x0042F910: cmp dword ptr [LocalPlayerCount], 0; je ...
inline constexpr std::array<unsigned char, 9> ActionTargetSignature = {
    0x83, 0x3D, 0x64, 0xD7, 0xDF, 0x00, 0x00, 0x74, 0x09};
// 0x0042FB61..0x0042FB73: player = LocalPlayers[0]; call player->vslot 4.
inline constexpr std::array<unsigned char, 19> ChaseStatePlayerSignature = {
    0x8B, 0x0D, 0x5C, 0xD7, 0xDF, 0x00, 0x8B, 0x09, 0xEB, 0x02, 0x33, 0xC9, 0x8B, 0x11, 0x8B, 0x42, 0x04, 0xFF, 0xD0};
// 0x0042FCC0: mov ecx, esi; call ChaseState.
inline constexpr std::array<unsigned char, 7> ChaseStateCallSignature = {0x8B, 0xCE, 0xE8, 0x19, 0xFE, 0xFF, 0xFF};
inline constexpr std::array<unsigned char, 7> GetPursuitSignature = {0x8B, 0x81, 0xF4, 0x11, 0x00, 0x00, 0xC3};
} // namespace NFSMODSDK::UC08::helicopter
