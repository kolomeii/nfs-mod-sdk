#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::vehicle
{
// PE32 disassembly: complete light-mask routines on this Steam image.
// IVehicle receiver in ECX, a 32-bit mask on the stack, callee pops four bytes.
// The three routines operate on the receiver's 32-bit field at +0x9C.
// The three entries are consecutive in the IVehicle secondary table of PVehicle.
inline constexpr std::uintptr_t PVehicleVtable = 0x00C19594;
inline constexpr std::size_t PVehicleInterfaceOffset = 0xB8;
inline constexpr std::size_t IsDestroyedSlot = 0xA8;
inline constexpr std::size_t IsActiveSlot = 0xB4;
inline constexpr std::size_t GetSimableSlot = 0x04;
inline constexpr std::size_t GetPositionSlot = 0x0C;
inline constexpr std::uintptr_t GetSimable = 0x006EAE00;
inline constexpr std::array<unsigned char, 20> GetSimableCode = {
    0x8D, 0x81, 0x48, 0xFF, 0xFF, 0xFF, 0x85, 0xC0, 0x74, 0x07, 0x8D, 0x81, 0x6C, 0xFF, 0xFF, 0xFF,
    0xC3, 0x33, 0xC0, 0xC3};
inline constexpr std::uintptr_t GetPosition = 0x006EB1C0;
inline constexpr std::array<unsigned char, 11> GetPositionThunk = {
    0x81, 0xE9, 0x94, 0x00, 0x00, 0x00, 0xE9, 0x05, 0xD9, 0xFF, 0xFF};
inline constexpr std::uintptr_t GetPositionFromSimable = 0x006E8AD0;
inline constexpr std::array<unsigned char, 16> GetPositionFromSimablePrefix = {
    0x83, 0x79, 0x48, 0x00, 0x74, 0x0A, 0x8B, 0x49, 0x48, 0x8B, 0x01, 0x8B, 0x50, 0x20, 0xFF, 0xE2};
inline constexpr std::size_t GetLightsSlot = 0xCC;
inline constexpr std::size_t EnableLightsSlot = 0xD0;
inline constexpr std::size_t DisableLightsSlot = 0xD4;
inline constexpr std::uintptr_t IsDestroyed = 0x006EAF90;
inline constexpr std::array<unsigned char, 19> IsDestroyedCode = {
    0x83, 0x79, 0x40, 0x00, 0x74, 0x0A, 0x8B, 0x49, 0x40, 0x8B, 0x01, 0x8B, 0x50, 0x18, 0xFF, 0xE2,
    0x32, 0xC0, 0xC3};
inline constexpr std::size_t LightFlagsOffset = 0x9C;
inline constexpr std::uintptr_t GetLights = 0x006EAFD0;
inline constexpr std::array<unsigned char, 19> GetLightsCode = {
    0x8B, 0x81, 0x9C, 0x00, 0x00, 0x00, 0x23, 0x44, 0x24, 0x04, 0xF7, 0xD8, 0x1B, 0xC0, 0xF7, 0xD8,
    0xC2, 0x04, 0x00};
inline constexpr std::uintptr_t EnableLights = 0x006CC110;
inline constexpr std::array<unsigned char, 13> EnableLightsCode = {
    0x8B, 0x44, 0x24, 0x04, 0x09, 0x81, 0x9C, 0x00, 0x00, 0x00, 0xC2, 0x04, 0x00};
inline constexpr std::uintptr_t DisableLights = 0x006CC120;
inline constexpr std::array<unsigned char, 15> DisableLightsCode = {
    0x8B, 0x44, 0x24, 0x04, 0xF7, 0xD0, 0x21, 0x81, 0x9C, 0x00, 0x00, 0x00, 0xC2, 0x04, 0x00};

// Static bootstrap address inventory. Prefixes verify disk identity, not hook overwrite length or ABI.
// AICopManager primary receiver at 455549. The published ICopMgr is secondary (+40).
inline constexpr std::uintptr_t BreakerManagerVtable = 0x00BDBA88;
inline constexpr std::size_t BreakerVehicles = 0xC4;
inline constexpr std::size_t BreakerVehicleCount = 0xCC;
inline constexpr std::uintptr_t CopDamageVtable = 0x00C1BD70;
inline constexpr std::size_t ResetDamageSlot = 0x10;
inline constexpr std::uintptr_t ResetCopDamage = 0x00726AF0;
inline constexpr std::array<unsigned char, 8> ResetCopDamagePrefix = {0x56,0x8B,0xF1,0xE8,0x28,0xF5,0xFF,0xFF};
inline constexpr std::uintptr_t ApplyExplosionSlot = 0x00C19578;
inline constexpr std::uintptr_t ExplosionVtable = 0x00C1944C;
inline constexpr std::uintptr_t ExplosionGetFlagsSlot = 0x00C1946C;
inline constexpr std::uintptr_t ApplyExplosionFlagsReturn = 0x006DA9D6;
inline constexpr std::uintptr_t UpdateBreakerZones = 0x0042D060;
inline constexpr std::array<unsigned char, 9> UpdateBreakerZonesBootstrapPrefix = {
    0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x83, 0xEC, 0x08};
inline constexpr std::uintptr_t UpdateBreakerZonesCall = 0x00455549;
inline constexpr std::array<unsigned char, 5> UpdateBreakerZonesCallBootstrapPrefix = {
    0xE8, 0x12, 0x7B, 0xFD, 0xFF};
inline constexpr std::uintptr_t ApplyExplosion = 0x006DA9C0;
inline constexpr std::array<unsigned char, 10> ApplyExplosionBootstrapPrefix = {
    0x83, 0xEC, 0x24, 0x53, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x40};
inline constexpr std::uintptr_t ApplyExplosionFlagsCall = 0x006DA9D4;
inline constexpr std::array<unsigned char, 9> ApplyExplosionFlagsCallBootstrapPrefix = {
    0xFF, 0xD2, 0x8B, 0xD8, 0xF6, 0xC3, 0x02, 0x75, 0x0C};
inline constexpr std::uintptr_t ExplosionGetFlags = 0x006EB080;
inline constexpr std::array<unsigned char, 4> ExplosionGetFlagsBootstrapPrefix = {
    0x8B, 0x41, 0x28, 0xC3};
inline constexpr std::uintptr_t DisableDamage = 0x0070E980;
inline constexpr std::array<unsigned char, 7> DisableDamageBootstrapPrefix = {
    0x6A, 0xFF, 0x68, 0x7F, 0xAA, 0xB9, 0x00};
inline constexpr std::uintptr_t PlayerGetSimable = 0x007C2C50;
inline constexpr std::array<unsigned char, 8> PlayerGetSimableBootstrapPrefix = {
    0x83, 0xE9, 0x20, 0xE9, 0xF8, 0x81, 0xD1, 0xFF};
inline constexpr std::uintptr_t PlayerGetPort = 0x004DAE50;
inline constexpr std::array<unsigned char, 4> PlayerGetPortBootstrapPrefix = {
    0x8B, 0x41, 0x18, 0xC3};
inline constexpr std::uintptr_t QueryInterface = 0x005F6700;
inline constexpr std::array<unsigned char, 9> QueryInterfaceBootstrapPrefix = {
    0x83, 0xEC, 0x08, 0x56, 0x8B, 0x71, 0x04, 0x8B, 0x09};
inline constexpr std::uintptr_t VehicleInterfaceKey = 0x00402990;
inline constexpr std::array<unsigned char, 6> VehicleInterfaceKeyBootstrapPrefix = {
    0xB8, 0x20, 0x9A, 0xBD, 0x00, 0xC3};
inline constexpr std::uintptr_t GetVehicleName = 0x006EAE30;
inline constexpr std::size_t GetVehicleNameSlot = 0x68;
inline constexpr std::array<unsigned char, 7> GetVehicleNameBootstrapPrefix = {
    0x8B, 0x41, 0x1C, 0x8B, 0x40, 0x18, 0xC3};
inline constexpr std::uintptr_t GetVehicleKey = 0x006EAE60;
inline constexpr std::array<unsigned char, 9> GetVehicleKeyBootstrapPrefix = {
    0xF6, 0x41, 0x24, 0x01, 0x74, 0x10, 0x8B, 0x49, 0x1C};
inline constexpr std::uintptr_t GetCollectionKey = 0x00462D20;
inline constexpr std::array<unsigned char, 6> GetCollectionKeyBootstrapPrefix = {
    0x8B, 0x01, 0x85, 0xC0, 0x74, 0x04};
inline constexpr std::uintptr_t DetachPlayer = 0x007C0E50;
inline constexpr std::array<unsigned char, 7> DetachPlayerBootstrapPrefix = {
    0x6A, 0xFF, 0x68, 0xAF, 0x40, 0xBB, 0x00};
inline constexpr std::uintptr_t PlayerDestroyCleanupCall = 0x007C2B32;
inline constexpr std::array<unsigned char, 5> PlayerDestroyCleanupCallBootstrapPrefix = {
    0xE8, 0x89, 0xDF, 0xFF, 0xFF};
inline constexpr std::uintptr_t PlayerDestroyCleanup = 0x007C0AC0;
inline constexpr std::array<unsigned char, 6> PlayerDestroyCleanupBootstrapPrefix = {
    0x51, 0xA1, 0x40, 0x99, 0x27, 0x01};
inline constexpr std::uintptr_t SimableOwnerHandle = 0x00402A10;
inline constexpr std::uintptr_t PVehicleSimableVtable = 0x00C1972C;
inline constexpr std::size_t PVehicleSimableInterfaceOffset = 0x24;
inline constexpr std::size_t SimableOwnerHandleSlot = 0x34;
inline constexpr std::array<unsigned char, 4> SimableOwnerHandleBootstrapPrefix = {
    0x8B, 0x41, 0x34, 0xC3};
inline constexpr std::uintptr_t SirenManagerUpdate = 0x00495F80;
inline constexpr std::array<unsigned char, 7> SirenManagerUpdateBootstrapPrefix = {
    0x6A, 0xFF, 0x68, 0xEB, 0x5E, 0xB9, 0x00};
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::vehicle
