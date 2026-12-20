#pragma once

#include <NFSMODSDK/Game.UC08/Resource/AssetLoadingAbi.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
#endif

namespace NFSMODSDK::UC08
{
// Partial game-owned view, not a C++ allocation/layout definition.
// Use only after executable verification, in the native resource-loading phase
// with initialized pools/handlers. Never call from DllMain or an arbitrary worker.
// BUN/BIN chunks and explicitly supported compression only: NOT an APT BIG loader.
class ResourceFile final
{
public:
    using Group = asset_loading::ResourceGroup;
    using Completion = void(__cdecl*)(void* context);

    // Creates an unloaded handle. The protected native entry must not be bypassed.
    // Flags are format-specific; their full bit meanings have not been recovered.
    [[nodiscard]] static ResourceFile* Create(const char* path, Group group, std::uint32_t flags,
                                            std::uint32_t offset = 0, std::uint32_t sizeOverride = 0)
    {
        using Method = ResourceFile*(__cdecl*)(const char*, Group, std::uint32_t, std::uint32_t, std::uint32_t);
        return NativeFunction<Method>{asset_loading::address::CreateResourceFile}(
            path, group, flags, offset, sizeOverride);
    }

    // Call before Load. allocatorContext is the native allocator token, not a CRT heap.
    // debugName is passed through the native string-table helper.
    void SetAllocation(std::uint32_t flags, std::uint32_t allocatorContext, const char* debugName)
    {
        using Method = void(__thiscall*)(ResourceFile*, std::uint32_t, std::uint32_t, const char*);
        NativeFunction<Method>{asset_loading::address::SetResourceAllocation}(this, flags, allocatorContext, debugName);
    }

    // Load once per handle. Callback/context must survive completion and any Release pump.
    // Completion carries no success/error status. Check expected registered resource keys.
    void Load(Completion callback, void* context)
    {
        using Method = void(__thiscall*)(ResourceFile*, Completion, void*);
        NativeFunction<Method>{asset_loading::address::LoadResourceFile}(this, callback, context);
    }

    // Both native processing stages finished. A missing/empty file may also be complete.
    bool IsComplete() const
    {
        using Method = bool(__thiscall*)(const ResourceFile*);
        return NativeFunction<Method>{GetExecutableBindings().missionAssets.resourceComplete}(this);
    }

    // Create + SetAllocation(default flags) + Load. Retain the returned handle.
    [[nodiscard]] static ResourceFile* Request(const char* path, Group group, std::uint32_t flags,
                                             std::uint32_t allocatorContext, Completion callback, void* context,
                                             std::uint32_t offset = 0, std::uint32_t sizeOverride = 0)
    {
        using Method = ResourceFile*(__cdecl*)(const char*, Group, std::uint32_t, std::uint32_t,
                                              Completion, void*, std::uint32_t, std::uint32_t);
        return NativeFunction<Method>{GetExecutableBindings().missionAssets.requestResource}(
            path, group, flags, allocatorContext, callback, context, offset, sizeOverride);
    }

    // Null is allowed. Unregisters chunks and frees the owned buffer/handle.
    // Destroy resource consumers first. May block and invoke callbacks while pumping;
    // defer until outside this file's callback. Do not release a Create-only handle:
    // the stock wait needs Load to have started. All copies become invalid on return.
    static void Release(ResourceFile* file)
    {
        using Method = void(__cdecl*)(ResourceFile*);
        NativeFunction<Method>{asset_loading::address::ReleaseResourceFile}(file);
    }

    ResourceFile(const ResourceFile&) = delete;
    ResourceFile& operator=(const ResourceFile&) = delete;

private:
    ResourceFile() = delete;
    ~ResourceFile() = delete;
};
} // namespace NFSMODSDK::UC08

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
