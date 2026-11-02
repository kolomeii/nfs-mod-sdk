#pragma once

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
} // namespace NFSMODSDK::UC08::asset_loading
