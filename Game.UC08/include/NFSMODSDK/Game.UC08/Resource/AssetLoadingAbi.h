#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::asset_loading
{
// Preferred VAs for executable_profile.hpp's SHA-256, PE32/i386 only.
// Evidence: asset-loading-20261018-01.json and big-loading-20261018-03.json
// in disassembly/evidence/sessions. Method names describe recovered behavior.
namespace address
{
inline constexpr std::uintptr_t CreateResourceFile = 0x006AC3D0;
inline constexpr std::uintptr_t SetResourceAllocation = 0x0069DE80;
inline constexpr std::uintptr_t LoadResourceFile = 0x006AE5F0;
inline constexpr std::uintptr_t IsResourceComplete = 0x0054A640;
inline constexpr std::uintptr_t RequestResourceFile = 0x006AE670;
inline constexpr std::uintptr_t ReleaseResourceFile = 0x006AF410;
inline constexpr std::uintptr_t ReadWholeFile = 0x006ABC20;
inline constexpr std::uintptr_t FreeFileBuffer = 0x0069E4A0;
inline constexpr std::uintptr_t MountVpak = 0x006AC760;
inline constexpr std::uintptr_t RegisterVlt = 0x006AC4F0;
inline constexpr std::uintptr_t GetAptAllocator = 0x00A1C310;
// Boot stage LoadCarsVaultsStage (stage 35, vtable 0x00BFC88C): Run is thiscall without
// stack arguments, plain RET. It calls LoadCarsVault 0x006AC850, which mounts
// GLOBAL\cars_vault.BIN as group "cars" through MountVpak(buffer, "cars", &bin, 0,
// [CarsVaultAllocatorContext], true), stores the vault in CarsVault, then frees the file buffer.
inline constexpr std::uintptr_t LoadCarsVaultsStageRun = 0x005F7690;
inline constexpr std::uintptr_t LoadCarsVaultsStageRunSlot = 0x00BFC890;
inline constexpr std::uintptr_t CarsVault = 0x00DB8F44;
inline constexpr std::uintptr_t CarsVaultAllocatorContext = 0x00D47508;
}

namespace vtable
{
inline constexpr std::uintptr_t AptContext = 0x00CA5E58;
inline constexpr std::uintptr_t AptAuxAssetPackageFactory = 0x00C30F74;
inline constexpr std::uintptr_t AptAuxPackage = 0x00C3069C;
inline constexpr std::uintptr_t AptAuxAsset = 0x00C2FFBC;
inline constexpr std::uintptr_t AssetIdTable = 0x00C30688;
}

// Byte offsets, not method indices. Unknown slots are deliberately not callable.
namespace slot
{
inline constexpr std::size_t Destroy = 0x00;
inline constexpr std::size_t AllocatorFree = 0x0C;
inline constexpr std::size_t CallbackComplete = 0x0C;
inline constexpr std::size_t FactoryLoad = 0x0C;
inline constexpr std::size_t PackageRelease = 0x0C;
inline constexpr std::size_t PackageGetAsset = 0x10;
inline constexpr std::size_t PackageRequestAsset = 0x14;
inline constexpr std::size_t PackageGetIdTable = 0x20;
inline constexpr std::size_t AssetGetSize = 0x0C;
inline constexpr std::size_t AssetGetData = 0x10;
inline constexpr std::size_t AssetGetId = 0x14;
inline constexpr std::size_t AssetGetPackage = 0x18;
inline constexpr std::size_t IdTableGetAptData = 0x04;
inline constexpr std::size_t IdTableGetConstants = 0x08;
inline constexpr std::size_t ContextLoadRoot = 0x14;
inline constexpr std::size_t ContextLoadTarget = 0x18;
}

namespace layout
{
inline constexpr std::size_t ResourceFileSize = 0x58;
inline constexpr std::size_t AptAuxPackageSize = 0x0C;
inline constexpr std::size_t AptAuxAssetSize = 0x14;
}

// Observed groups, not a complete reconstruction of the game's enumeration.
enum class ResourceGroup : std::uint32_t
{
    Global = 1,
    Frontend = 2,
    InGame = 3
};

enum class AptAssetId : std::uint32_t
{
    Movie = 0,
    Constants = 1
};

inline constexpr std::uint32_t DefaultResourceAllocationFlags = 0x2000;
inline constexpr std::uint32_t StockVaultReadFlags = 0x1040;
inline constexpr std::uint32_t DefaultAptAllocator = 0;
inline constexpr std::uint32_t AptFreeFlags = 0;
inline constexpr std::uint32_t DestroyWithoutFree = 0;
inline constexpr std::int32_t PackageLoadSuccess = 0;
inline constexpr std::int32_t PackageLoadFailure = -1;
inline constexpr std::uint32_t StockVaultMountFlags = 0;

// Whole entry instructions from the supported disk image (relocations stripped).
inline constexpr std::array<unsigned char, 9> LoadCarsVaultsStageRunSignature = {
    0x6A, 0x01, 0xE8, 0xB9, 0x51, 0x0B, 0x00, 0x59, 0xC3};
inline constexpr std::array<unsigned char, 8> ReadWholeFilePrefix = {0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10, 0x85, 0xFF};
inline constexpr std::array<unsigned char, 8> FreeFileBufferPrefix = {0x57, 0x8B, 0x7C, 0x24, 0x08, 0x85, 0xFF, 0x74};
inline constexpr std::array<unsigned char, 8> MountVpakPrefix = {0x83, 0xEC, 0x4C, 0xA1, 0xB8, 0x59, 0xD7, 0x00};
} // namespace NFSMODSDK::UC08::asset_loading
