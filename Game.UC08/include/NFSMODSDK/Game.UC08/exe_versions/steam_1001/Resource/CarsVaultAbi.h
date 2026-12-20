#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::cars_vault
{
// LoadCarsVaultsStage primary vtable; Run has no stack arguments.
inline constexpr std::uintptr_t StageVtable = 0x00BFB86C;
inline constexpr std::uintptr_t StageRunSlot = 0x00BFB870;
inline constexpr std::uintptr_t StageRun = 0x005F77D0;
inline constexpr std::uintptr_t LoadCarsVault = 0x006AC7D0;
inline constexpr std::uintptr_t ReadWholeFile = 0x006ABBC0;
inline constexpr std::uintptr_t MountVpak = 0x006AC6E0;
inline constexpr std::uintptr_t FreeFileBuffer = 0x0069E670;
inline constexpr std::uintptr_t CarsVault = 0x00DA51C4;
inline constexpr std::uintptr_t AllocatorContext = 0x00D3BDB0;

inline constexpr std::array<unsigned char, 9> StageRunSignature =
    {0x6A, 0x01, 0xE8, 0xF9, 0x4F, 0x0B, 0x00, 0x59, 0xC3};
inline constexpr std::array<unsigned char, 8> ReadWholeFilePrefix =
    {0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10, 0x85, 0xFF};
inline constexpr std::array<unsigned char, 8> MountVpakPrefix =
    {0x83, 0xEC, 0x4C, 0xA1, 0x88, 0x1C, 0xD6, 0x00};
inline constexpr std::array<unsigned char, 8> FreeFileBufferPrefix =
    {0x57, 0x8B, 0x7C, 0x24, 0x08, 0x85, 0xFF, 0x74};
}
