#pragma once

#include <NFSMODSDK/Game.MW05/Common.h>

#include <NFSMODSDK/Game.MW05/Hud/HudMinimapEnums.h>

#include <cstdint>

namespace NFSMODSDK::MW05
{
// Non-owning object view over the game's HudMinimap instance. Native lifetime
// remains controlled by FE/HUD code; this wrapper is valid only for the
// duration of the hooked HudMinimap::Tick call.
class CHudMinimap final
{
public:
    explicit CHudMinimap(native::HudMinimap* pNativeMinimap);

    bool IsValid() const;
    native::HudMinimap* GetNativeObject() const;
    native::FEObject* GetPlayerMarker(EPlayerMinimapMarker marker) const;
    std::uint32_t GetColorCycle() const;

    // Temporarily bypass the stock pursuit visibility gate for this marker update.
    void UpdatePoliceVehicle(native::IVehicle* pVehicle, bool bypassPursuitVisibilityGate) const;

    bool SetPolicePlayerState(EPolicePlayerMinimapState state);

    static std::uint32_t ResolvePolicePlayerColor(EPolicePlayerMinimapState state, std::uint32_t nColorCycle);

private:
    bool SetMarkerColor(native::FEObject* pMarker, std::uint32_t color) const;

    native::HudMinimap* m_pNativeMinimap = nullptr;
};
} // namespace NFSMODSDK::MW05
