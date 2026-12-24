#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::equipment_support
{
namespace wheel_damage
{
// Chassis step 727227 calls ISpikeable+4, not the parallel IWheelDamage interface.
inline constexpr std::uintptr_t SpikeableKey = 0x00409DB0;
inline constexpr std::uintptr_t GetSpikeState = 0x006FA780;
inline constexpr std::size_t StateSlot = 0x04;
inline constexpr unsigned WheelCount = 4;
inline constexpr unsigned Blown = 2;
inline constexpr std::array<unsigned char, 5> GetSpikeStatePrefix{0x56, 0x8B, 0xF1, 0x8B, 0x8E};
}

namespace chassis
{
// EEnableAIPhysics (683425..6834A6) uses these IVehicle slots to select
// chassis/engine behavior and apply overrides through the vehicle factory.
inline constexpr std::uintptr_t SetBehaviorOverride = 0x006EC370;
inline constexpr std::uintptr_t ClearBehaviorOverride = 0x006DAAD0;
inline constexpr std::uintptr_t ApplyBehaviorOverrides = 0x006F3240;
inline constexpr std::uintptr_t SuspensionCategory = 0x00DFAEA4;
inline constexpr unsigned HumanBehavior = 0x8E5ADA27; // stock racers pvehicle: ChassisHuman
inline constexpr std::uintptr_t SimpleTable = 0x00C1F74C;
inline constexpr std::uintptr_t HumanTable = 0x00C1F564;
inline constexpr std::size_t Chassis = 0x38; // PVehicle's current IChassis (6F1126).
inline constexpr std::size_t SetSlot = 0x10;
inline constexpr std::size_t ClearSlot = 0x14;
inline constexpr std::size_t ApplySlot = 0x18;
// PVehicle override map, relative to IVehicle; lookup at 6DAADF and 8AC0A0.
inline constexpr std::size_t OverrideRoot = 0xC8;
inline constexpr std::size_t Greater = 0x00;
inline constexpr std::size_t Less = 0x04;
inline constexpr std::size_t Key = 0x10;
inline constexpr std::size_t Value = 0x14;
inline constexpr std::array<unsigned char, 5> SetPrefix{0x83, 0xEC, 0x08, 0x8B, 0x44};
inline constexpr std::array<unsigned char, 5> ClearPrefix{0x51, 0x53, 0x56, 0x57, 0x8B};
inline constexpr std::array<unsigned char, 7> ApplyPrefix{0x80, 0xB9, 0xD8, 0, 0, 0, 0};
}

// ESpawnRoadblock dispatch at 69924D..699282 calls ICopMgr +60 with the
// target ISimable, a roadblock-config key and a mission-only flag. Zero key
// follows regular selection at 451AA7..451B7C; use false for ordinary pursuit gear.
inline constexpr std::uintptr_t RequestRoadblock = 0x0043EAE0;
inline constexpr std::size_t RequestRoadblockSlot = 0x60;
inline constexpr std::size_t PursuitRoadblock = 0xDC; // Written by 0x004187D0.
inline constexpr std::array<unsigned char, 8> RequestRoadblockPrefix{0x8B, 0x44, 0x24, 0x04, 0x56, 0x8B, 0xF1, 0x50};

// Roadblock factory 452150 uses the same native "spikestrip" preset.
// Constructor 899729 selects this deployable interface, not the generic smackable vtable.
namespace spikes
{
inline constexpr std::uintptr_t HashPreset = 0x00463970;
inline constexpr std::uintptr_t Create = 0x00899B30;
inline constexpr std::uintptr_t Vtable = 0x00C35298;
inline constexpr std::uintptr_t Destroy = 0x00899770;
inline constexpr std::uintptr_t Deploy = 0x00899990;
inline constexpr std::size_t DeploySlot = 8;
inline constexpr std::uintptr_t Ground = 0x0088FDD0;
inline constexpr std::uintptr_t Orientation = 0x007B6430;
inline constexpr std::array<unsigned char, 5> CreatePrefix{0x8B, 0x44, 0x24, 0x0C, 0x8B};
inline constexpr std::array<unsigned char, 6> DeployPrefix{0x81, 0xEC, 0xC4, 0, 0, 0};
inline constexpr std::array<unsigned char, 6> GroundPrefix{0xA1, 0x68, 0xDD, 0x34, 0x01, 0x83};
inline constexpr std::array<unsigned char, 5> OrientationPrefix{0x83, 0xEC, 0x10, 0x0F, 0x57};
}

namespace ground
{
// ICopMgr::SpawnCop copies this payload into the intrusive queue after the two links.
// The placement callback borrows the payload, not the queue node.
inline constexpr std::size_t FleeSlot = 0x18;
inline constexpr std::size_t Loader = 0x50;
inline constexpr std::size_t LoadHandle = 0x08;
inline constexpr std::size_t SpawnSize = 0x50;
inline constexpr std::array<unsigned char, 10> InitSpawnCode{0x8B,0xC1,0x8B,0x4C,0x24,0x04,0xF3,0x0F,0x10,0x44};
inline constexpr std::array<unsigned char, 11> ProcessSpawnCode{0x83,0xEC,0x38,0x53,0x55,0x56,0x57,0x8B,0x7C,0x24,0x4C};
inline constexpr std::array<unsigned char, 9> FindLoadedCode{0x8D,0x41,0x08,0x8B,0x08,0x3B,0xC8,0x74,0x15};
inline constexpr std::array<unsigned char, 9> FleeCode{0x51,0x8B,0x81,0xBC,0xEC,0xFF,0xFF,0x8B,0x50};
inline constexpr std::size_t BlockPrologue = 7;
inline constexpr std::array<unsigned char, 13> BlockCode{0x64,0xA1,0,0,0,0,0x50,0x81,0xEC,0xBC,3,0,0};
inline constexpr char FleeGoal[] = "AIGoalFleePursuit";
inline constexpr std::size_t SetSpeedSlot = 0xC0;
inline constexpr std::array<unsigned char, 12> SetSpeedCode{0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x18, 0x57, 0x8B, 0xF9};
inline constexpr std::size_t RamSlot = 0x1C;
inline constexpr std::size_t Capacity = 0x40; // ICopMgr + 0x40 = AICopManager + 0x80
inline constexpr std::size_t Occupied = 0x8C; // excludes queued requests without a vehicle
inline constexpr std::size_t RequestOffset = 2 * sizeof(std::uint32_t);
inline constexpr std::size_t Vehicle = 0;
inline constexpr std::size_t Preset = 0x04;
inline constexpr std::size_t Position = 0x28;
inline constexpr std::size_t Direction = 0x34;
inline constexpr std::size_t Group = 0x44;
inline constexpr unsigned HeavyGroup = 0x1000;
inline constexpr std::size_t WaveSize = 0xA4; // AIPursuit +0x204 .. +0x2A8
inline constexpr std::size_t WaveVehicles = 0x0C;
inline constexpr std::size_t WaveCount = 0x14;
inline constexpr std::size_t WavePointer = 0x10;
inline constexpr std::size_t SupportKey = 0x48;
inline constexpr std::size_t PlaceSupportSlot = 0x7C;
inline constexpr std::size_t ActivateSupportSlot = 0xAC;
inline constexpr std::size_t GetSupportKeySlot = 0x94;
inline constexpr std::size_t SetSupportKeySlot = 0x98;
inline constexpr std::size_t WaveInitOffset = 0x24;
inline constexpr std::array<unsigned char, 11> WaveInitCode{0x8B,0xF1,0x89,0x74,0x24,0x10,0x8D,0x7E,8,0x33,0xDB};
inline constexpr std::array<unsigned char, 9> ResetWaveCode{0x56,0x8B,0xF1,0x8D,0x4E,8,0xC6,6,0};
inline constexpr std::array<unsigned char, 10> CountSpawnCode{0x56,0x8B,0x74,0x24,8,0x85,0xF6,0x57,0x8B,0xF9};
inline constexpr std::array<unsigned char, 9> PlaceSupportCode{0xD9,0xE8,0x53,0x8B,0x5C,0x24,8,0x56,0x57};
inline constexpr std::array<unsigned char, 9> ActivateSupportCode{0x53,0x56,0x8B,0xF1,0x8B,0x46,0xBC,0x8B,0x50};
inline constexpr std::array<unsigned char, 4> GetSupportKeyCode{0x8D,0x41,0x34,0xC3};
inline constexpr std::array<unsigned char, 10> SetSupportKeyCode{0x8B,0x44,0x24,4,0x89,0x41,0x34,0xC2,4,0};
inline constexpr std::array<unsigned char, 10> CountPursuerCode{0x83,0xEC,8,0x56,0x8B,0xF1,0x8B,0x4C,0x24,0x10};
inline constexpr char SuvPreset[] = "cop_car_suv";
inline constexpr char HeadOnGoal[] = "AIGoalHeadOnRam";
inline constexpr char PursuitGoal[] = "AIGoalPursuit";
// Skip the relocated SEH handler address at the start of the road navigator.
inline constexpr std::size_t RoadPrologue = 7;
inline constexpr std::array<unsigned char, 13> RoadCode{0x64, 0xA1, 0, 0, 0, 0, 0x50, 0x81, 0xEC, 0x20, 3, 0, 0};
inline constexpr std::array<unsigned char, 11> AimCode{0x83, 0xEC, 0x34, 0x53, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x4F, 0x30};
inline constexpr std::array<unsigned char, 10> RamCode{0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0xBC, 0xEC, 0xFF, 0xFF};
inline constexpr std::array<unsigned char, 4> CanSpawnCode{0xFF, 0xD2, 0x84, 0xC0};
inline constexpr std::array<unsigned char, 9> PlaceCode{0x83, 0xEC, 0x48, 0x53, 0x55, 0x56, 0x57, 0x8B, 0xF9};
inline constexpr std::array<unsigned char, 9> JoinCode{0x83, 0xEC, 0x14, 0x53, 0x56, 0x8B, 0x74, 0x24, 0x20};
}

// ESpawnCop chooses cop_heli + group 0x10 in ordinary pursuit mode and
// calls the cop manager slot 0x20. The manager copies the pose into its queue.
namespace air
{
inline constexpr std::uintptr_t SpawnCop = 0x0043E250;
inline constexpr std::size_t SpawnCopSlot = 0x20;
inline constexpr std::size_t SpawnQueue = 0x1B0; // primary +0x1F0, ICopMgr this is primary +0x40
inline constexpr std::size_t SpawnQueueNodePreset = 0xC; // next, prev, then SpawnRequest with preset at +4
inline constexpr std::uintptr_t QueueCanSpawnReturn = 0x0043754E;
inline constexpr unsigned HelicopterGroup = 0x10;
inline constexpr std::array<unsigned char, 8> SpawnCopPrefix{0x83, 0xEC, 0x50, 0x56, 0x8B, 0xF1, 0x8B, 0x06};
}
}

namespace NFSMODSDK::UC08::exe_versions::securom_1001::heavy_support
{
inline constexpr std::uintptr_t Ram = 0x0041A7F0;
inline constexpr std::uintptr_t RoadPose = 0x00424D10;
inline constexpr std::uintptr_t PlaceCall = 0x0042C442;
inline constexpr std::uintptr_t Place = 0x0042BAB0;
inline constexpr std::uintptr_t Join = 0x00423C70;
inline constexpr std::uintptr_t AimCall = 0x0041FAC3;
inline constexpr std::uintptr_t ConstructWave = 0x0043B1C0;
inline constexpr std::uintptr_t ResetWave = 0x00432200;
inline constexpr std::uintptr_t CountSpawn = 0x00403610;
inline constexpr std::uintptr_t PlaceSupport = 0x00425CB0;
inline constexpr std::uintptr_t ActivateSupport = 0x00425D30;
inline constexpr std::uintptr_t GetSupportKey = 0x00902A70;
inline constexpr std::uintptr_t SetSupportKey = 0x0049E630;
inline constexpr std::uintptr_t CountPursuer = 0x004478E0;
inline constexpr std::uintptr_t InitSpawn = 0x00403480;
inline constexpr std::uintptr_t ProcessSpawn = 0x0042C1F0;
inline constexpr std::uintptr_t FindLoaded = 0x0089F830;
inline constexpr std::uintptr_t OfficerTable = 0x00BDDC74;
inline constexpr std::uintptr_t Flee = 0x0040D5C0;
inline constexpr std::uintptr_t DeployBlock = 0x00451600;
inline constexpr std::uintptr_t SetSpeed = 0x006D2110;
inline constexpr std::uintptr_t Aim = 0x004133D0;
}
