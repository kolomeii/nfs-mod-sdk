#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::memcard
{
// MemcardSaveGame primary table; Defaults is an adjusting thunk (ECX += C4h).
inline constexpr std::uintptr_t SaveGameVtable = 0x00BEE9BC;
inline constexpr std::size_t LoadSlot = 0x0C;
inline constexpr std::size_t DefaultsSlot = 0x58;
inline constexpr std::size_t DataSizeSlot = 0x80;
inline constexpr std::uintptr_t Load = 0x005798B0;
inline constexpr std::uintptr_t Defaults = 0x0056C2C0;
inline constexpr std::uintptr_t DefaultsImpl = 0x0056BF80;
inline constexpr std::uintptr_t DataSize = 0x005598C0;
inline constexpr std::uintptr_t ManagerSingleton = 0x00D996D0;
inline constexpr std::size_t SaveData = 0x04;
inline constexpr std::size_t SkipLoad = 0xBC;
inline constexpr std::size_t LoadComplete = 0xBE;
inline constexpr std::size_t SuppressDefaults = 0x60;

// FEUserProfileInitStage primary table, slot +4 tail-jumps to CreateUserProfile.
inline constexpr std::uintptr_t InitStageVtable = 0x00BFB6F8;
inline constexpr std::size_t InitializeSlot = 0x04;
inline constexpr std::uintptr_t Initialize = 0x005F76F0;
inline constexpr std::uintptr_t CreateUserProfile = 0x0052E380;

// ECX = 16-byte digest output; stack = data, byte count; RET 8.
// SaveDigestCall writes the result at file + 0. LoadDigestCall only verifies it.
inline constexpr std::uintptr_t ComputeDigest = 0x006AEA80;
inline constexpr std::uintptr_t SaveDigestCall = 0x0056BF3C;
inline constexpr std::uintptr_t LoadDigestCall = 0x0056BD5F;
inline constexpr std::size_t FileSize = 0x7A800;
inline constexpr std::size_t DigestSize = 0x10;
inline constexpr std::size_t RootOffset = 0x1C0;
inline constexpr std::uintptr_t RootChunkName = 0x00BEDC0C;
inline constexpr std::uintptr_t AllocatorFill = 0x004B7DAE;
inline constexpr std::array<unsigned char, 11> AllocatorFillSignature =
    {0x68, 0xAA, 0x00, 0x00, 0x00, 0x57, 0xE8, 0xED, 0x63, 0x3F, 0x00};
inline constexpr unsigned char UnusedTailFill = AllocatorFillSignature[1];

inline constexpr std::array<unsigned char, 11> DefaultsSignature =
    {0x81, 0xC1, 0xC4, 0x00, 0x00, 0x00, 0xE9, 0xB5, 0xFC, 0xFF, 0xFF};
inline constexpr std::array<unsigned char, 5> InitSignature = {0xE9, 0x8B, 0x6C, 0xF3, 0xFF};
inline constexpr std::array<unsigned char, 7> LoadPrefix = {0x53, 0x56, 0x8B, 0xF1, 0x33, 0xDB, 0x39};
inline constexpr std::array<unsigned char, 7> ComputeDigestPrefix = {0x6A, 0xFF, 0x68, 0xCB, 0x90, 0xBA, 0x00};
inline constexpr std::array<unsigned char, 5> SaveDigestCallSignature = {0xE8, 0x3F, 0x2B, 0x14, 0x00};
}
