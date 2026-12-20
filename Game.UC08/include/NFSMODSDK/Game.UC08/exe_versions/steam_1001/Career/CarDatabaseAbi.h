#pragma once

#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Runtime.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::car_database
{
inline constexpr std::uintptr_t UserProfileSingleton = 0x00D8E1A4;
inline constexpr std::size_t CarDatabaseOffset = 0x88;
inline constexpr std::uintptr_t SqlDatabaseSingleton = 0x0128461C;
inline constexpr std::uintptr_t ReadDatabaseInt = 0x00820C70;
inline constexpr std::uintptr_t WriteDatabaseInt = 0x00821C20;
inline constexpr std::uintptr_t CreatePresetRecord = 0x00524D60;
inline constexpr std::uintptr_t CreateOwnedRecord = 0x0052D120;
// This call alone enforces the ten-preset allowance. Stock cars use a different counter.
inline constexpr std::uintptr_t OwnedPresetCountCall = 0x0052D187;
inline constexpr std::uintptr_t OwnedPresetLimit = 0x0052D18C;
inline constexpr std::uintptr_t CountMatchingRecords = 0x0051D260;
inline constexpr unsigned OwnedPresetFilter = 0xF0100;
inline constexpr std::array<unsigned char, 5> OwnedPresetLimitCheck = {0x83, 0xF8, 0x0A, 0x7C, 0x11};
inline constexpr std::uintptr_t ConstructPresetRide = 0x00410720;
inline constexpr std::uintptr_t FindAttribute = 0x004649B0;
inline constexpr std::uintptr_t DestroyAttrib = 0x00468820;
inline constexpr std::uintptr_t HasLoadError = 0x005595F0;

inline constexpr std::array<unsigned char, 7> DatabaseIntPrefix = {0x6A, 0xFF, 0x68, 0xD8, 0x5B, 0xBB, 0x00};
inline constexpr std::array<unsigned char, 7> CreatePresetPrefix = {0x6A, 0xFF, 0x68, 0x70, 0x9B, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> CreateOwnedPrefix = {0x6A, 0xFF, 0x68, 0xC8, 0x9F, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> ConstructPresetRidePrefix = {0x6A, 0xFF, 0x68, 0x98, 0x60, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 6> FindAttributePrefix = {0x8B, 0x09, 0x85, 0xC9, 0x74, 0x05};
inline constexpr std::array<unsigned char, 6> DestroyAttribPrefix = {0x8B, 0x01, 0x85, 0xC0, 0x74, 0x35};
inline constexpr std::array<unsigned char, 7> HasLoadErrorPrefix = {0x80, 0x3D, 0xE4, 0x96, 0xD9, 0x00, 0x00};

}
