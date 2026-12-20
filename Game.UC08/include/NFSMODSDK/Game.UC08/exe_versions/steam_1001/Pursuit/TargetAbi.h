#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit_target
{
// The native constructor links the caller-owned object's node into TargetRegistry.
// The ordinary destructor unlinks it without freeing the object's storage.
inline constexpr std::uintptr_t Construct = 0x00416E40;
inline constexpr std::uintptr_t Set = 0x00416ED0;
inline constexpr std::uintptr_t Refresh = 0x004088F0;
inline constexpr std::uintptr_t Destroy = 0x00416EB0;
inline constexpr std::uintptr_t TargetRegistry = 0x00D1F2F8;
inline constexpr std::size_t StorageSize = 0x44;
inline constexpr std::size_t Target = 0x1C;
inline constexpr std::size_t Active = 0x2C;

inline constexpr std::array<unsigned char, 9> ConstructPrefix = {
    0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04, 0x89, 0x48, 0x0C};
inline constexpr std::array<unsigned char, 8> SetPrefix = {
    0x56, 0x8B, 0x74, 0x24, 0x08, 0x3B, 0x71, 0x1C};
inline constexpr std::array<unsigned char, 7> RefreshPrefix = {
    0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x2C, 0x00};
inline constexpr std::array<unsigned char, 18> DestroyCode = {
    0xC7, 0x01, 0x8C, 0xAA, 0xBD, 0x00, 0x8B, 0x41, 0x04, 0x8B, 0x49, 0x08,
    0x89, 0x01, 0x89, 0x48, 0x04, 0xC3};

inline constexpr std::uintptr_t AllocateTargetSizeArgument = 0x00441EB4;
inline constexpr std::uintptr_t ConstructTargetCall = 0x00441ECD;
inline constexpr std::uintptr_t StackTargetSetCall = 0x004280D4;
inline constexpr std::uintptr_t RegisterTargetNode = 0x00416E8C;
inline constexpr std::uintptr_t ConstructReturn = 0x00416EA0;
inline constexpr std::uintptr_t SetTargetFields = 0x00416F00;
inline constexpr std::uintptr_t SetRefreshCall = 0x00416F07;
inline constexpr std::uintptr_t RefreshReturn = 0x004089CD;
inline constexpr std::uintptr_t RemoveSimableReadTargets = 0x00431C0A;
inline constexpr std::uintptr_t RemoveSimableClearTarget = 0x00431C30;
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit_target
