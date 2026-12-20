#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/VehicleAbi.h>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::feedback
{
// HUDManager::Update, HeatMeter and the local pursuit blackboard producer.
inline constexpr std::uintptr_t MaskCall = 0x5D5113, GetMask = 0x5CA090;
// FEngHud owns EventZoneTrigger at +344. Update takes one stack argument.
inline constexpr std::uintptr_t EventTable = 0x00BF9098;
inline constexpr std::uintptr_t EventUpdateSlot = 0x00BF909C;
inline constexpr std::uintptr_t EventUpdate = 0x005CDAB0;
inline constexpr std::uintptr_t Animate = 0x0054D7B0;
inline constexpr std::uintptr_t IsAnimation = 0x0054D8B0;
inline constexpr std::uintptr_t SetText = 0x005A3680;
inline constexpr std::uintptr_t TextFormat = 0x00BF8658;
inline constexpr std::uintptr_t FindObject = 0x00585A30;
inline constexpr std::array<unsigned char, 9> EventUpdatePrefix = {0x56,0x8B,0xF1,0x8B,0x0D,0xC0,0x6D,0xDE,0x00};
inline constexpr std::uintptr_t HeatTable = 0xBF9080, Visible = 0x54D780;
inline constexpr std::uintptr_t HeatCall = 0x5C4123, ReadFloat = 0x519380;
inline constexpr std::uintptr_t Construct = 0x51AA80, Bind = 0x5263B0, Update = 0x5261B0;
inline constexpr std::uintptr_t UpdateSlot = 0xBE6ED4, UpdateQuery = 0x5261CF, BindQuery = 0x5263D8;
inline constexpr std::array<unsigned char, 8> ConstructPrefix{0x0F,0x57,0xC0,0x8B,0xC1,0x33,0xC9,0x89};
inline constexpr std::array<unsigned char, 8> BindPrefix{0x8B,0x44,0x24,0x08,0x57,0x8B,0xF9,0x8B};
inline constexpr std::array<unsigned char, 8> VisiblePrefix{0x8B,0x44,0x24,0x04,0x85,0xC0,0x74,0x1E};

// LocalPlayer::GetSimable adjustor shared by ICause and SoundAI.
inline constexpr std::uintptr_t PlayerJump = 0x7C2C53, PlayerSimable = 0x4DAE50;
inline constexpr std::uintptr_t SoundAI = 0x1284380, SoundTable = 0xC2628C;
inline constexpr std::array<std::uintptr_t, 6> SuspectCalls{
    0x7DC188, 0x7DC1A4, 0x7DC2DD, 0x7DC30D, 0x7DC438, 0x7DC468};
inline constexpr std::array<std::uintptr_t, 4> CollisionIdentityReturns{
    0x433063, 0x433279, 0x4334B1, 0x433507};
inline constexpr std::uintptr_t Collision = 0x432F10, Report = 0x621A70;
// ICause queries IPursuitAI on the other body before assigning its target.
// The same packet's two owner handles are resolved at 41FA73 and 41FA90.
inline constexpr std::uintptr_t CopKey = 0x00402A60;
inline constexpr std::uintptr_t ResolveBody = 0x0041C190;
// SoundAI secondary collision listener (+40), thiscall(packet), before impact filters.
inline constexpr std::uintptr_t ContactSlot = 0x00C26244;
inline constexpr std::uintptr_t Contact = 0x007D64B0;
inline constexpr std::array<unsigned char, 11> ContactPrefix = {0x81,0xEC,0xAC,0x00,0x00,0x00,0x53,0x55,0x8B,0xAC,0x24};
// AIVehicleRacer::SetGoal, slot FC. Reapplying the current key is a no-op.
inline constexpr std::uintptr_t SetGoal = 0x00425840;
inline constexpr std::array<unsigned char, 9> SetGoalPrefix = {0x56,0x8B,0xF1,0x8B,0x86,0x00,0x12,0x00,0x00};
inline constexpr std::array<unsigned char, 9> ResolveBodyPrefix = {0x8B,0x54,0x24,0x04,0x85,0xD2,0x74,0x21,0xA1};
// ENISScreenFlash(float, float) is constructed in the standard event pool.
// Its constructor immediately applies the effect to view 1.
inline constexpr std::uintptr_t ScreenFlash = 0x0066A8A0;
inline constexpr std::uintptr_t ViewManager = 0x00EA00E4;
inline constexpr std::size_t ScreenFlashSize = 0x10;
inline constexpr std::array<unsigned char, 9> ScreenFlashPrefix = {0x6A,0xFF,0x68,0xE8,0x79,0xBA,0x00,0x64,0xA1};
inline constexpr std::array<std::uintptr_t, 4> CollisionSlots{0xBDBF7C, 0xBDC2B0, 0xBDC600, 0xBDD6A8};
inline constexpr std::array<std::uintptr_t, 8> ReportCalls{
    0x433078, 0x43328F, 0x4334C7, 0x43C51F, 0x4541A5, 0x7B5E76, 0x7B5EA6, 0x7B5ED6};
inline constexpr std::uintptr_t Penalty = 0x6082D0, Allocate = 0x544FD0, ConstructReport = 0x66C2C0;
inline constexpr std::uintptr_t Speeding = 0x7B5E60, Reckless = 0x7B5E90, Racing = 0x7B5EC0;
inline constexpr std::uintptr_t SpeedingThreshold = 0xBFC140, RacingThreshold = 0xBFC144, RecklessThreshold = 0xBFC148;
inline constexpr std::uintptr_t InvalidContact = 0x428EB0, SuspensionKey = 0x402940, GameTime = 0x7B61A0;
inline constexpr std::uintptr_t SpeedToMph = 0xBD9780, OffroadMinimumSpeed = 0xD1F164;
inline constexpr std::uintptr_t PursuitReportWindow = 0xBDB150, OffroadCooldown = 0xBD8F00;
inline constexpr auto Query = vehicle::QueryInterface, VehicleKey = vehicle::VehicleInterfaceKey;
}
