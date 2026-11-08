#pragma once

#include <NFSMODSDK/Game.UC08/Resource/AssetLoadingAbi.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
#endif

namespace NFSMODSDK::UC08
{
// Partial interface views for the verified x86 EXE. No compiler-generated vtables:
// dispatch uses explicit byte slots, so unknown methods do not shift the ABI.
// Call on live native objects in the owning UI phase after executable verification.
// Names of methods and AptContext describe behavior, not recovered source symbols.
// These views cannot be constructed, copied, inherited from or deleted with C++ delete.
class AptAuxPackage;
class AptAuxAsset;

// Opaque NATIVE callback objects, deliberately not std::function/C function pointers.
// Both receive (result, int32 status) at virtual slot CallbackComplete, thiscall/RET 8.
// The stock callback implementations manage their own lifetime and can delete themselves.
// Callbacks may fire synchronously (cached package, GetAsset) or later (file I/O).
// Custom callback construction/allocation/other vtable slots are not exposed here.
class AptPackageLoadCallback;
class AptAssetLoadCallback;

namespace apt_abi
{
// Types for forwarding an existing native callback, not for constructing its object.
using PackageLoadComplete = void(__thiscall*)(AptPackageLoadCallback*, AptAuxPackage*, std::int32_t);
using AssetLoadComplete = void(__thiscall*)(AptAssetLoadCallback*, AptAuxAsset*, std::int32_t);
}

class AptAssetIdTable final
{
public:
    std::uint32_t GetMovieId() const
    {
        using Method = std::uint32_t(__thiscall*)(const AptAssetIdTable*);
        return GetVirtualMethod<Method>(this, asset_loading::slot::IdTableGetAptData)(this);
    }

    std::uint32_t GetConstantsId() const
    {
        using Method = std::uint32_t(__thiscall*)(const AptAssetIdTable*);
        return GetVirtualMethod<Method>(this, asset_loading::slot::IdTableGetConstants)(this);
    }

    AptAssetIdTable(const AptAssetIdTable&) = delete;
    AptAssetIdTable& operator=(const AptAssetIdTable&) = delete;

private:
    AptAssetIdTable() = delete;
    ~AptAssetIdTable() = delete;
};

class AptAuxAsset final
{
public:
    std::uint32_t GetSize() const
    {
        using Method = std::uint32_t(__thiscall*)(const AptAuxAsset*);
        return GetVirtualMethod<Method>(this, asset_loading::slot::AssetGetSize)(this);
    }

    // Borrowed payload inside the BIG buffer, valid only while this asset is alive.
    // Null is possible even when GetAsset returned status 0. APT relocation mutates it.
    const void* GetData() const
    {
        using Method = const void*(__thiscall*)(const AptAuxAsset*);
        return GetVirtualMethod<Method>(this, asset_loading::slot::AssetGetData)(this);
    }

    std::uint32_t GetId() const
    {
        using Method = std::uint32_t(__thiscall*)(const AptAuxAsset*);
        return GetVirtualMethod<Method>(this, asset_loading::slot::AssetGetId)(this);
    }

    // Borrowed package; this call does not add a reference. Do not Release this result.
    AptAuxPackage* GetPackage() const
    {
        using Method = AptAuxPackage*(__thiscall*)(const AptAuxAsset*);
        return GetVirtualMethod<Method>(this, asset_loading::slot::AssetGetPackage)(this);
    }

    // For an owned result of GetAsset only, never an asset borrowed from a live movie.
    // Mirrors A1E500: destructor(flags=0), then free via the selected APT allocator.
    // Calling the deleting destructor with flags=1 selects a different free route.
    // Invalidates this asset and payload; its destructor releases the package reference.
    void Destroy()
    {
        using GetAllocator = void*(__cdecl*)(std::uint32_t);
        using Destructor = void*(__thiscall*)(AptAuxAsset*, std::uint32_t);
        using Free = void(__thiscall*)(void*, void*, std::uint32_t);
        void* allocator = NativeFunction<GetAllocator>{asset_loading::address::GetAptAllocator}(
            asset_loading::DefaultAptAllocator);
        GetVirtualMethod<Destructor>(this, asset_loading::slot::Destroy)(this, asset_loading::DestroyWithoutFree);
        GetVirtualMethod<Free>(allocator, asset_loading::slot::AllocatorFree)(
            allocator, this, asset_loading::AptFreeFlags);
    }

    AptAuxAsset(const AptAuxAsset&) = delete;
    AptAuxAsset& operator=(const AptAuxAsset&) = delete;

private:
    AptAuxAsset() = delete;
    ~AptAuxAsset() = delete;
};

class AptAuxPackage final
{
public:
    // Drops ONE owned reference; may destroy this package and its archive buffer.
    // Each returned asset separately retains the package until asset->Destroy().
    void Release()
    {
        using Method = void(__thiscall*)(AptAuxPackage*);
        GetVirtualMethod<Method>(this, asset_loading::slot::PackageRelease)(this);
    }

    // id is the numeric BIG member name, not a bStringHash. outAsset must be non-null
    // and must not hold an unreleased asset. Caller owns the returned asset.
    // Stock code can return 0 with null asset/data: inspect BOTH before use.
    // Validate archive structure/member bounds before handing custom BIGs to the engine.
    std::int32_t GetAsset(std::uint32_t id, AptAuxAsset** outAsset)
    {
        using Method = std::int32_t(__thiscall*)(AptAuxPackage*, std::uint32_t, AptAuxAsset**);
        return GetVirtualMethod<Method>(this, asset_loading::slot::PackageGetAsset)(this, id, outAsset);
    }

    // Stock implementation calls the callback synchronously; result ownership passes to it.
    void RequestAsset(std::uint32_t id, AptAssetLoadCallback& callback)
    {
        using Method = void(__thiscall*)(AptAuxPackage*, std::uint32_t, AptAssetLoadCallback*);
        GetVirtualMethod<Method>(this, asset_loading::slot::PackageRequestAsset)(this, id, &callback);
    }

    // Borrowed native table. Do not destroy it.
    const AptAssetIdTable* GetIdTable() const
    {
        using Method = const AptAssetIdTable*(__thiscall*)(const AptAuxPackage*);
        return GetVirtualMethod<Method>(this, asset_loading::slot::PackageGetIdTable)(this);
    }

    AptAuxPackage(const AptAuxPackage&) = delete;
    AptAuxPackage& operator=(const AptAuxPackage&) = delete;

private:
    AptAuxPackage() = delete;
    ~AptAuxPackage() = delete;
};

class AptAuxAssetPackageFactory final
{
public:
    // Native naming: PoliceCareer.swf -> UI/PoliceCareer.big. Path buffers are 256 bytes;
    // caller must supply a short logical name. Arbitrary external paths are not confirmed.
    // Callback receives one owned package reference on success, null/-1 on I/O failure.
    // This reads the archive only; it does NOT create/relocate an APT movie or resolve imports.
    void Load(const char* logicalName, AptPackageLoadCallback& callback)
    {
        using Method = void(__thiscall*)(AptAuxAssetPackageFactory*, const char*, AptPackageLoadCallback*);
        GetVirtualMethod<Method>(this, asset_loading::slot::FactoryLoad)(this, logicalName, &callback);
    }

    AptAuxAssetPackageFactory(const AptAuxAssetPackageFactory&) = delete;
    AptAuxAssetPackageFactory& operator=(const AptAuxAssetPackageFactory&) = delete;

private:
    AptAuxAssetPackageFactory() = delete;
    ~AptAuxAssetPackageFactory() = delete;
};

class AptContext final
{
public:
    // Uses the context selected by the owning FE controller; there is no global getter here.
    // Queues load -> relocation -> imports -> readiness. Return is not a readiness signal.
    // Does not register menu navigation or a new FE controller. Named textures must already
    // be registered in the native texture system (BIG string members are not PNG payloads).
    void Load(const char* logicalName, const char* target)
    {
        using Method = void(__thiscall*)(AptContext*, const char*, const char*);
        GetVirtualMethod<Method>(this, asset_loading::slot::ContextLoadTarget)(this, logicalName, target);
    }

    // Explicitly replaces _level0 of this context. Do not use on an unrelated live screen.
    void LoadRoot(const char* logicalName)
    {
        using Method = void(__thiscall*)(AptContext*, const char*);
        GetVirtualMethod<Method>(this, asset_loading::slot::ContextLoadRoot)(this, logicalName);
    }

    // Tick, preload/readiness and unload are intentionally not guessed: preload uses a
    // hidden result pointer and an owned AptFile reference, not an ordinary raw pointer.
    AptContext(const AptContext&) = delete;
    AptContext& operator=(const AptContext&) = delete;

private:
    AptContext() = delete;
    ~AptContext() = delete;
};
} // namespace NFSMODSDK::UC08

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
