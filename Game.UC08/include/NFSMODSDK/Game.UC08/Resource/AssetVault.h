#pragma once

#include <NFSMODSDK/Game.UC08/Resource/AssetLoadingAbi.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>

namespace NFSMODSDK::UC08::asset_vault
{
// Opaque registered AttribSys object. This is not an Attrib::Instance.
class Vault;

// Low-level entry points for already validated containers, after executable verification
// and native AttribSys initialization. Invoke in the owning native loading phase.
// A mounted vault alone does not rebuild event databases or create race controllers.

// Native allocation, not malloc/new. Release the source file via FreeFileBuffer.
[[nodiscard]] inline void* ReadWholeFile(const char* path, std::uint32_t* outSize,
                                       std::uint32_t flags = asset_loading::StockVaultReadFlags)
{
    using Method = void*(__cdecl*)(const char*, std::uint32_t*, std::uint32_t);
    return NativeFunction<Method>{asset_loading::address::ReadWholeFile}(path, outSize, flags);
}

// Only for the original ReadWholeFile result, when no retained BIN data points into it.
// This is NOT vault teardown and must not free the registered BIN copy.
inline void FreeFileBuffer(void* buffer)
{
    using Method = void(__cdecl*)(void*);
    NativeFunction<Method>{asset_loading::address::FreeFileBuffer}(buffer);
}

// Preconditions: validate VPAK directory, internalName existence, BIN/VLT offsets and sizes;
// the native function has no missing-entry guard. Load dependencies first, use unique names.
// copyBin=true permits freeing the source file after mounting (stock cars_vault route).
// copyBin=false keeps BIN inside the source; retain that buffer for the vault's lifetime.
// outBinData (optional) receives the copy or alias; neither may be freed while registered.
// The returned Vault is game-owned. A complete unload contract is not yet recovered.
[[nodiscard]] inline Vault* MountVpak(void* validatedBuffer, const char* internalName, void** outBinData,
                                    std::uint32_t allocationFlags, std::uint32_t allocatorContext, bool copyBin)
{
    using Method = Vault*(__cdecl*)(void*, const char*, void**, std::uint32_t, std::uint32_t, bool);
    return NativeFunction<Method>{asset_loading::address::MountVpak}(
        validatedBuffer, internalName, outBinData, allocationFlags, allocatorContext, copyBin);
}

// Lower-level VLT registration: associated BIN/dependencies must already be registered.
// A repeated name returns the cached vault; it does NOT merge or replace collections.
// Auxiliary output ownership is unresolved: retain it; no generic Free/Unmount is exposed.
[[nodiscard]] inline Vault* RegisterVlt(const char* name, void* validatedData, std::uint32_t size, void** outAux)
{
    using Method = Vault*(__cdecl*)(const char*, void*, std::uint32_t, void**);
    return NativeFunction<Method>{asset_loading::address::RegisterVlt}(name, validatedData, size, outAux);
}
} // namespace NFSMODSDK::UC08::asset_vault
