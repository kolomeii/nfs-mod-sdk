#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::vehicle
{
namespace address
{
inline constexpr std::uintptr_t ApplyExplosion = 0x006DAC20;
inline constexpr std::uintptr_t ApplyExplosionSlot = 0x00C1A568;
inline constexpr std::uintptr_t ExplosionVtable = 0x00C1A43C;
inline constexpr std::uintptr_t ExplosionGetFlags = 0x009112A0;
inline constexpr std::uintptr_t ExplosionGetFlagsSlot = 0x00C1A45C;
inline constexpr std::uintptr_t ApplyExplosionFlagsCall = 0x006DAC34;
inline constexpr std::uintptr_t ApplyExplosionFlagsReturn = 0x006DAC36;
inline constexpr std::uintptr_t DisableDamage = 0x0070E830;
inline constexpr std::uintptr_t UpdateBreakerZones = 0x0042D190;
inline constexpr std::uintptr_t UpdateBreakerZonesCall = 0x00455689;
inline constexpr std::uintptr_t CopManagerVtable = 0x00BDCA88;
inline constexpr std::uintptr_t LocalPlayers = 0x00DFD75C;
inline constexpr std::uintptr_t LocalPlayerCount = 0x00DFD764;
inline constexpr std::uintptr_t PlayerGetSimable = 0x007C2C50;
inline constexpr std::uintptr_t PlayerGetPort = 0x008F5200;
inline constexpr std::uintptr_t LocalPlayerVtable = 0x00C25A04;
inline constexpr std::uintptr_t RecordablePlayerVtable = 0x00C25BF4;
inline constexpr std::uintptr_t OnlineLocalPlayerVtable = 0x00C25E14;
inline constexpr std::uintptr_t QueryInterface = 0x004A9570;
inline constexpr std::uintptr_t VehicleInterfaceKey = 0x004029A0;
inline constexpr std::uintptr_t PVehicleVtable = 0x00C1A584;
inline constexpr std::uintptr_t GetVehicleName = 0x006EAD60;
inline constexpr std::uintptr_t GetVehicleKey = 0x006EAD80;
inline constexpr std::uintptr_t GetCollectionKey = 0x00462D00;
inline constexpr std::uintptr_t IsDestroyed = 0x006EAEA0;
inline constexpr std::uintptr_t GetLights = 0x006EAEE0;
inline constexpr std::uintptr_t EnableLights = 0x006CC1D0;
inline constexpr std::uintptr_t DisableLights = 0x006CC1E0;
inline constexpr std::uintptr_t DetachPlayerSlot = 0x00C25AA0;
inline constexpr std::uintptr_t RecordableDetachPlayerSlot = 0x00C25C90;
inline constexpr std::uintptr_t OnlineDetachPlayerSlot = 0x00C25EB0;
inline constexpr std::uintptr_t DetachPlayer = 0x007C0E20;
inline constexpr std::uintptr_t PlayerDestroyCleanupCall = 0x007C2AF2;
inline constexpr std::uintptr_t PlayerDestroyCleanup = 0x007C0A90;
inline constexpr std::uintptr_t SimableOwnerHandle = 0x0071FCF0;
inline constexpr std::uintptr_t SirenManagerUpdateSlot = 0x00BE1494;
inline constexpr std::uintptr_t SirenManagerUpdate = 0x00496090;
inline constexpr std::uintptr_t CarAudioDataList = 0x00D2A8FC;
inline constexpr std::uintptr_t CarAudioDataCount = 0x00D2A904;
inline constexpr std::uintptr_t SimableAudioMapEntries = 0x00D4F7DC;
inline constexpr std::uintptr_t SimableAudioMapCount = 0x00D4F7E4;
} // namespace address

inline constexpr std::array<std::uintptr_t, 3> LocalPlayerVtables = {
    address::LocalPlayerVtable, address::RecordablePlayerVtable, address::OnlineLocalPlayerVtable};

namespace layout
{
inline constexpr std::size_t ExplodeableToVehicle = 0x0C;
inline constexpr std::size_t ManagerBreakerZones = 0x6C;
inline constexpr std::size_t BreakerZoneCount = 0x08; // Relative to list sentinel.
inline constexpr std::size_t BreakerZonePosition = 0x08; // Relative to list node.
inline constexpr std::size_t BreakerZoneRadius = 0x18;
inline constexpr std::size_t BreakerZoneSize = 0x1C;
inline constexpr unsigned MaxBreakerZones = 4096;
inline constexpr std::size_t VehicleDamage = 0x40;
inline constexpr std::size_t DisableDamageSlot = 0x1C;
inline constexpr std::size_t PlayerGetSimableSlot = 0x04;
inline constexpr std::size_t PlayerGetPortSlot = 0x38;
inline constexpr std::size_t InterfaceOwner = 0x04;
inline constexpr std::size_t SimableOwnerHandle = 0x34;
inline constexpr std::size_t PlayerAttachment = 0x30;
inline constexpr std::size_t PlayerInterface = 0x44;
inline constexpr std::size_t PlayerListable = 0x08;
inline constexpr unsigned MaxLocalPlayers = 8;
inline constexpr std::size_t IsDestroyedSlot = 0xA8;
inline constexpr std::size_t GetLightsSlot = 0xCC;
inline constexpr std::size_t GetVehicleKeySlot = 0x74;
inline constexpr std::size_t EnableLightsSlot = 0xD0;
inline constexpr std::size_t DisableLightsSlot = 0xD4;
inline constexpr std::size_t CarAudioCategory = 0x274;
inline constexpr std::size_t CarAudioActive = 0x278;
inline constexpr std::size_t CarAudioObjectHandle = 0x280;
inline constexpr std::size_t CarAudioPursuitHeat = 0x2A4;
inline constexpr std::size_t CarAudioLightFlags = 0x2A8;
inline constexpr unsigned MaxCarAudioData = 1024;
inline constexpr unsigned MaxSimableAudioEntries = 4096;
} // namespace layout

inline constexpr unsigned ExplosionAffectsVehicles = 0x02;
inline constexpr unsigned ExplosionAffectsHumans = 0x04;
inline constexpr unsigned EmergencyLights = 0x0000F000; // LIGHT_COPS, separate from the siren flag.
inline constexpr unsigned DefaultLightsKey = 0x23;      // Keyboard scan code H; native defaults leave it free.
inline constexpr unsigned PoliceAudioCategory = 2;
inline constexpr unsigned char AudioEmergencyLights = 1;
inline constexpr float MinimumSirenHeat = 1.0f;

struct EntrySignature
{
    std::uintptr_t address;
    std::array<unsigned char, 16> bytes;
    std::size_t size;
};
inline constexpr std::array<EntrySignature, 22> EntrySignatures = {{
    {address::UpdateBreakerZones, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x83, 0xEC, 0x08}, 9},
    {address::UpdateBreakerZonesCall, {0xE8, 0x02, 0x7B, 0xFD, 0xFF}, 5},
    {address::ApplyExplosion, {0x83, 0xEC, 0x24, 0x53, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x40}, 10},
    {address::ApplyExplosionFlagsCall, {0xFF, 0xD2, 0x8B, 0xD8, 0xF6, 0xC3, 0x02, 0x75, 0x0C}, 9},
    {address::ExplosionGetFlags, {0x8B, 0x41, 0x28, 0xC3}, 4},
    {address::DisableDamage, {0x6A, 0xFF, 0x68, 0xFF, 0x66, 0xBA, 0x00}, 7},
    {address::PlayerGetSimable, {0x83, 0xE9, 0x20, 0xE9, 0xA8, 0x25, 0x13, 0x00}, 8},
    {address::PlayerGetPort, {0x8B, 0x41, 0x18, 0xC3}, 4},
    {address::QueryInterface, {0x83, 0xEC, 0x08, 0x56, 0x8B, 0x71, 0x04, 0x8B, 0x09}, 9},
    {address::VehicleInterfaceKey, {0xB8, 0x20, 0xAA, 0xBD, 0x00, 0xC3}, 6},
    {address::GetVehicleName, {0x8B, 0x41, 0x1C, 0x8B, 0x40, 0x18, 0xC3}, 7},
    {address::GetVehicleKey, {0xF6, 0x41, 0x24, 0x01, 0x74, 0x10, 0x8B, 0x49, 0x1C}, 9},
    {address::GetCollectionKey, {0x8B, 0x01, 0x85, 0xC0, 0x74, 0x04}, 6},
    {address::IsDestroyed, {0x83, 0x79, 0x40, 0x00, 0x74, 0x0A, 0x8B, 0x49, 0x40}, 9},
    {address::GetLights, {0x8B, 0x81, 0x9C, 0x00, 0x00, 0x00, 0x23, 0x44, 0x24, 0x04}, 10},
    {address::EnableLights, {0x8B, 0x44, 0x24, 0x04, 0x09, 0x81, 0x9C, 0x00, 0x00, 0x00, 0xC2, 0x04, 0x00}, 13},
    {address::DisableLights, {0x8B, 0x44, 0x24, 0x04, 0xF7, 0xD0, 0x21, 0x81, 0x9C, 0x00, 0x00, 0x00}, 12},
    {address::DetachPlayer, {0x6A, 0xFF, 0x68, 0xBF, 0x69, 0xBA, 0x00}, 7},
    {address::PlayerDestroyCleanupCall, {0xE8, 0x99, 0xDF, 0xFF, 0xFF}, 5},
    {address::PlayerDestroyCleanup, {0x51, 0xA1, 0x40, 0xD7, 0x28, 0x01}, 6},
    {address::SimableOwnerHandle, {0x8B, 0x41, 0x34, 0xC3}, 4},
    {address::SirenManagerUpdate, {0x6A, 0xFF, 0x68, 0xAB, 0x61, 0xB9, 0x00}, 7},
}};
} // namespace NFSMODSDK::UC08::vehicle
