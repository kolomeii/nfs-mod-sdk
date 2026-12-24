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
