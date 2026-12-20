#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/VehicleAbi.h>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::feedback
{
// Boot request for GLOBAL\INGAMEB.LZC and IGenericMessage::ShowMessage.
inline constexpr std::uintptr_t RequestInGameB = 0x005F6DA7;
inline constexpr std::uintptr_t ShowMessageSlot = 0x00BF8CB8;
inline constexpr std::uintptr_t ShowMessage = 0x005CCE50;
inline constexpr std::array<unsigned char, 12> ShowMessagePrefix = {
    0x53,0x8B,0x5C,0x24,0x18,0x55,0x56,0x57,0x8B,0x7C,0x24,0x28};
// PVehicle::ISimable::GetPlayer in the player-only branches of
// AICopManager::OnPerpEscaped and the FEPlayerPostPursuit producer.
inline constexpr std::uintptr_t ResultPlayerSlot = vehicle::PVehicleSimableVtable + 0x20;
inline constexpr std::uintptr_t ResultPlayer = 0x008D1620;
inline constexpr std::array<unsigned char, 4> ResultPlayerPrefix = {0x8B,0x41,0x54,0xC3};
inline constexpr std::array<std::uintptr_t, 3> ResultPlayerReturns{0x41D741, 0x41D92F, 0x41DE62};

// EShowMilestones::OnPauseRequest and FE::PostRace's pursuit-only summary.
// WantedCommand consumes and deletes FEPlayerPostPursuit during screen setup.
inline constexpr std::uintptr_t PauseManager = 0x00D992BC;
inline constexpr std::uintptr_t RequestPause = 0x0054E8F0;
inline constexpr unsigned PostPursuitState = 14, PostPursuitSummary = 3;
inline constexpr std::uintptr_t EnsurePostPursuit = 0x00523120, PostPursuitInstance = 0x00D8E1B8;
inline constexpr std::uintptr_t FormatSummaryCall = 0x005B3A4F, FormatSummary = 0x005A8710;
inline constexpr std::uintptr_t AddSummaryTime = 0x005A73B0, AddSummaryCount = 0x00565890;
inline constexpr std::size_t SetSummaryTitle = 0x5C;
inline constexpr std::array<unsigned char, 9> RequestPausePrefix = {0x6A,0xFF,0x68,0x1F,0xAA,0xB9,0x00,0x64,0xA1};
inline constexpr std::array<unsigned char, 8> EnsurePostPursuitPrefix = {0xA1,0xB8,0xE1,0xD8,0x00,0x56,0x33,0xF6};
inline constexpr std::array<unsigned char, 9> FormatSummaryPrefix = {0x56,0x8B,0xF1,0x8B,0x0D,0x14,0xDB,0xD2,0x00};
inline constexpr std::array<unsigned char, 6> AddSummaryTimePrefix = {0x81,0xEC,0x08,0x01,0x00,0x00};
inline constexpr std::array<unsigned char, 6> AddSummaryCountPrefix = {0x81,0xEC,0x84,0x00,0x00,0x00};

struct PostPursuit
{
    std::uintptr_t table;
    unsigned outcome, event, deployed, disabled, field14, count;
    unsigned reserved[5];
    float seconds;
};
struct WantedCommand
{
    unsigned header[6];
    unsigned deployed, disabled;
    unsigned reserved[2];
    unsigned count;
    unsigned other[5];
    float seconds;
};
static_assert(offsetof(PostPursuit, seconds) == 0x30 && offsetof(WantedCommand, seconds) == 0x40);

// DrawRaceCar -> DrawPerformanceCar -> DrawCar. The base call populates
// one render packet for the current IVehicle, including its world-space HUD.
inline constexpr std::uintptr_t DrawCarCall = 0x0072F87C, DrawCar = 0x0072F150;
inline constexpr std::size_t DrawVehicle = 0x84;
inline constexpr std::array<unsigned char, 9> DrawCarPrefix = {0x83,0xEC,0x20,0x56,0x57,0x8B,0x7C,0x24,0x2C};
inline constexpr std::uintptr_t ReadDrawVehicle = 0x0072F3DA;
inline constexpr std::array<unsigned char, 13> ReadDrawVehiclePrefix = {
    0x8B,0x8E,0x84,0x00,0x00,0x00,0x8B,0x11,0x8B,0x42,0x04,0xFF,0xD0};
inline constexpr std::uintptr_t WriteDamageBar = 0x0072F453;
inline constexpr std::array<unsigned char, 23> WriteDamageBarPrefix = {
    0x89,0x87,0xC4,0x00,0x00,0x00,0xF3,0x0F,0x11,0x87,0xBC,0x00,0x00,0x00,
    0x8B,0x4D,0x6C,0x89,0x8F,0xC0,0x00,0x00,0x00};
struct CarDrawPacket
{
    std::byte beforeIndicator[0xBC];
    float fraction;
    unsigned texture, color;
    unsigned markerTexture, markerColor;
};
static_assert(offsetof(CarDrawPacket, fraction) == 0xBC && offsetof(CarDrawPacket, texture) == 0xC0 &&
              offsetof(CarDrawPacket, color) == 0xC4 && offsetof(CarDrawPacket, markerTexture) == 0xC8 &&
              offsetof(CarDrawPacket, markerColor) == 0xCC);

// FEngHud's service returns after mask propagation and widget updates.
inline constexpr std::uintptr_t HudServiceSlot = 0x00BF8FC8, HudService = 0x005D51D0;
inline constexpr std::array<unsigned char, 13> HudServicePrefix = {
    0x8B,0x44,0x24,0x04,0x56,0x8B,0xF1,0x3B,0x86,0x64,0x03,0x00,0x00};
// AIPursuit::UpdateMeters compares the arrest accumulator against this threshold.
inline constexpr std::size_t ArrestElapsed = 0x04;
inline constexpr std::uintptr_t ArrestThreshold = 0x00BD9A68;
// HUDManager::Update, HeatMeter and the local pursuit blackboard producer.
inline constexpr std::uintptr_t MaskCall = 0x5D5113, GetMask = 0x5CA090;
// FEngHud owns EventZoneTrigger at +344. Update takes one stack argument.
inline constexpr std::uintptr_t EventTable = 0x00BF9098;
inline constexpr std::uintptr_t EventUpdateSlot = 0x00BF909C;
// FeHudManager consumes the local HUD queue after the EventZoneTrigger update.
inline constexpr std::uintptr_t PeekHUDActionCall = 0x005CD846, PeekAction = 0x006820A0;
inline constexpr std::uintptr_t RequestDrivingPause = 0x005C9F70;
inline constexpr std::array<unsigned char, 8> RequestDrivingPausePrefix = {0x6A,0xFF,0x68,0x7F,0xFD,0xB9,0x00,0x64};
inline constexpr std::array<unsigned char, 8> PeekActionPrefix = {0x83,0x79,0x04,0x00,0x7E,0x13,0x8B,0x41};
inline constexpr std::uintptr_t EventUpdate = 0x005CDAB0;
inline constexpr std::uintptr_t Animate = 0x0054D7B0;
inline constexpr std::uintptr_t IsAnimation = 0x0054D8B0;
inline constexpr std::uintptr_t SetText = 0x005A3680;
inline constexpr std::uintptr_t TextFormat = 0x00BF8658;
// FEngHud's generic lookup returns groups, strings and images. FindImage
// rejects every type except FEImage, including the patrol card containers.
inline constexpr std::uintptr_t FindImage = 0x00585A30;
inline constexpr std::uintptr_t FindObject = 0x005859C0;
inline constexpr std::array<unsigned char, 11> FindObjectResult = {
    0xE8,0x9C,0x5D,0x05,0x00,0x85,0xC0,0x75,0x02,0x33,0xC0};
inline constexpr std::uintptr_t FindObjectReturnPath = 0x005859DF;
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
// RoadDirection asks for the road, rigid body heading and speed separately.
inline constexpr std::uintptr_t PositionJump = 0x007C2C93, PlayerPosition = 0x007C3470;
inline constexpr std::array<std::uintptr_t, 2> PositionCalls{0x7DC41A, 0x7E2132};
// SoundAI IPlayer::GetSimable only: outcome, motion, damage, world
// contact, model/telemetry and the service's deferred vehicle reports.
inline constexpr std::array<std::uintptr_t, 24> SuspectCalls{
    0x7CFBAE, 0x7CFC42, 0x7CFCA9, 0x7CFCBB, 0x7CFCF7, 0x7CFD23,
    0x7CFF24, 0x7CFF35, 0x7CFF74, 0x7D008C, 0x7D046C, 0x7D3DAD,
    0x7D71AC, 0x7D71C7, 0x7DC188, 0x7DC1A4, 0x7DC2DD, 0x7DC30D,
    0x7DC438, 0x7DC468, 0x7DCBE1, 0x7E2E02, 0x7E2E3A, 0x7E2E72};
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
