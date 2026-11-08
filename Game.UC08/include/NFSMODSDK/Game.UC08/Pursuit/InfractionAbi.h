#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

// pushfd + pushad in the naked CALL adapter; shared with both assembler dialects.
#define PC_UC08_COLLISION_SAVED_STATE_BYTES 36

namespace NFSMODSDK::UC08::infraction
{
namespace address
{
inline constexpr std::uintptr_t Collision = 0x004330B0;
inline constexpr std::uintptr_t Report = 0x00621750;
inline constexpr std::uintptr_t CalculatePenalty = 0x00607FD0;
inline constexpr std::uintptr_t AllocateEvent = 0x00545050;
inline constexpr std::uintptr_t ConstructReport = 0x0066C300;
inline constexpr std::uintptr_t SetSpeeding = 0x007B5E90;
inline constexpr std::uintptr_t SetRecklessDriving = 0x007B5EC0;
inline constexpr std::uintptr_t SetRacing = 0x007B5EF0;
inline constexpr std::uintptr_t InvalidRoadContact = 0x00428F90;
inline constexpr std::uintptr_t IsPlayerPursuit = 0x00417E50;
inline constexpr std::uintptr_t GameTime = 0x007B61D0;
inline constexpr std::uintptr_t SpeedingThreshold = 0x00BFD160;
inline constexpr std::uintptr_t RacingThreshold = 0x00BFD164;
inline constexpr std::uintptr_t RecklessThreshold = 0x00BFD168;
inline constexpr std::uintptr_t OffroadMinimumSpeed = 0x00D222D4;
inline constexpr std::uintptr_t SpeedToMph = 0x00BDA780;
inline constexpr std::uintptr_t OffroadCooldown = 0x00BD9F00;
inline constexpr std::uintptr_t PursuitReportWindow = 0x00BDC150;
inline constexpr std::uintptr_t SuspensionKey = 0x00402950;
inline constexpr std::array<std::uintptr_t, 4> CollisionSlots = {0x00BDCF7C, 0x00BDD2B0, 0x00BDD600, 0x00BDE6A8};
inline constexpr std::array<std::uintptr_t, 8> ReportCalls = {
    0x00433218, 0x0043342F, 0x00433667, 0x0043C74F, 0x004542E5, 0x007B5EA6, 0x007B5ED6, 0x007B5F06};
// Only these LocalPlayer::GetSimable calls test the source of the current
// ICause collision. Other callers, including steering and HUD, keep the player.
inline constexpr std::array<std::uintptr_t, 4> CollisionIdentityReturns = {
    0x00433203, 0x00433419, 0x00433651, 0x004336A7};
inline constexpr std::array<std::uintptr_t, 3> CollisionReportReturns = {0x0043321D, 0x00433434, 0x0043366C};
inline constexpr std::array<std::uintptr_t, 3> SpeedReportReturns = {0x007B5EAB, 0x007B5EDB, 0x007B5F0B};
inline constexpr std::uintptr_t DestructionIdentityCall = 0x00433201;
inline constexpr std::uintptr_t AssaultIdentityCall = 0x00433417;
inline constexpr std::uintptr_t HitAndRunIdentityCall = 0x0043364F;
inline constexpr std::uintptr_t CollisionCostIdentityCall = 0x004336A5;
inline constexpr std::uintptr_t CollisionVehicleQueryCall = 0x004333A9;
inline constexpr std::uintptr_t CollisionFrame = 0x004330BD;
inline constexpr std::uintptr_t CollisionAssaultGates = 0x004333D7;
inline constexpr std::uintptr_t CollisionCulpritGate = 0x004333FF;
inline constexpr std::uintptr_t CollisionFrameExit = 0x004336F8;
} // namespace address
namespace layout
{
inline constexpr std::size_t CauseToSimable = 0x1364;
inline constexpr std::size_t PlayerSimableThisAdjustment = 0x20;
inline constexpr unsigned ReportEventSize = 0x10;
inline constexpr unsigned SpeedFlagStorageSize = 0x08;
inline constexpr std::size_t VehicleSpeed = 0xBC;
inline constexpr std::size_t VehicleOffroadSpeed = 0xC8;
inline constexpr std::size_t VehicleAI = 0xDC;
inline constexpr std::size_t VehicleAIPrimaryAdjustment = 0x44;
inline constexpr std::size_t AIPursuit = 0xC0;
inline constexpr std::size_t PursuitReportEnabled = 0x188;
inline constexpr std::size_t PursuitUnseenTime = 0x2B0;
inline constexpr std::size_t CollisionFirstBody = 0x3C;
inline constexpr std::size_t CollisionSecondBody = 0x4C;
// At the guarded 4333A9 call: caller ESP+16 == callee return-slot+1E.
inline constexpr std::size_t CollisionCulpritFromReturnSlot = 0x1E;
inline constexpr std::size_t CollisionSourceFirstFromReturnSlot = 0x1F;
inline constexpr std::size_t CollisionImpactFromReturnSlot = 0x6C;
} // namespace layout
inline constexpr unsigned PoliceAssault = 0x08;
inline constexpr unsigned HitAndRun = 0x10;
inline constexpr unsigned Destruction = 0x20;
inline constexpr unsigned ResistingArrest = 0x40;
inline constexpr unsigned Offroad = 0x80;
inline constexpr std::array<vehicle::EntrySignature, 20> EntrySignatures = {{
    {address::Collision, {0x6A, 0xFF, 0x68, 0x78, 0x21, 0xB9, 0x00}, 7},
    {address::Report, {0x6A, 0xFF, 0xE9, 0xEF, 0xDD, 0xE7, 0xFF}, 7},
    {address::CalculatePenalty, {0x6A, 0xFF, 0x68, 0x7E, 0x2A, 0xBA, 0x00}, 7},
    {address::AllocateEvent, {0x8B, 0x44, 0x24, 0x04}, 4},
    {address::ConstructReport, {0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04, 0x8B, 0xC1}, 8},
    {address::SetSpeeding, {0x53, 0x8A, 0x5C, 0x24, 0x08, 0x84, 0xDB, 0x56, 0x8B, 0xF1}, 10},
    {address::SetRecklessDriving, {0x53, 0x8A, 0x5C, 0x24, 0x08, 0x84, 0xDB, 0x56, 0x8B, 0xF1}, 10},
    {address::SetRacing, {0x53, 0x8A, 0x5C, 0x24, 0x08, 0x84, 0xDB, 0x56, 0x8B, 0xF1}, 10},
    {address::InvalidRoadContact, {0x6A, 0xFF, 0x68, 0x38, 0x1F, 0xB9, 0x00}, 7},
    {address::IsPlayerPursuit, {0x8B, 0x81, 0xCC, 0x00, 0x00, 0x00, 0x85, 0xC0}, 8},
    {address::GameTime, {0xD9, 0x05, 0x04, 0xCE, 0x28, 0x01, 0xC3}, 7},
    {address::DestructionIdentityCall, {0xFF, 0xD0, 0x8B, 0x74, 0x24, 0x18, 0x39, 0x86, 0x9C, 0xEC, 0xFF, 0xFF}, 12},
    {address::AssaultIdentityCall, {0xFF, 0xD0, 0x8B, 0x4C, 0x24, 0x18, 0x39, 0x81, 0x9C, 0xEC, 0xFF, 0xFF}, 12},
    {address::HitAndRunIdentityCall, {0xFF, 0xD0, 0x8B, 0x4C, 0x24, 0x18, 0x39, 0x81, 0x9C, 0xEC, 0xFF, 0xFF}, 12},
    {address::CollisionCostIdentityCall, {0xFF, 0xD2, 0x39, 0x86, 0x9C, 0xEC, 0xFF, 0xFF}, 8},
    {address::CollisionVehicleQueryCall, {0xE8, 0xC2, 0x61, 0x07, 0x00, 0x8B, 0x4E, 0x04}, 8},
    {address::CollisionFrame, {0x50, 0x83, 0xEC, 0x40, 0x53, 0x55, 0x56, 0x57}, 8},
    {address::CollisionAssaultGates, {0x84, 0xDB, 0x74, 0x5B, 0x38, 0x44, 0x24, 0x64, 0x74, 0x55}, 10},
    {address::CollisionCulpritGate, {0x80, 0x7C, 0x24, 0x16, 0x00, 0x74, 0x34}, 7},
    {address::CollisionFrameExit, {0x59, 0x5F, 0x5E, 0x5D, 0x5B, 0x83, 0xC4, 0x4C, 0xC2, 0x0C, 0x00}, 11},
}};
} // namespace NFSMODSDK::UC08::infraction
