#pragma once

#include <NFSMODSDK/Core/Vector3.h>

namespace NFSMODSDK::UC08
{
class ISimable;

// Borrowed game-owned interface; resolve again after a callback or world change.
class IVehicle
{
public:
    // ABI check, not a lifetime check. The caller must borrow a live object.
    bool IsSupported() const;
    bool IsDestroyed() const;
    bool IsActive() const;
    void DeactivateAI();
    void Disable();
    unsigned GetVehicleKey() const;
    const char* GetVehicleName() const;
    bool AreEmergencyLightsOn() const;
    void SetEmergencyLights(bool enabled);
    // Copies the current position in physics/world coordinates.
    bool GetPosition(Vector3& position) const;
    // Current vehicle speed in metres per second.
    bool GetSpeed(float& speed) const;
    bool GetMotion(Vector3& forward, Vector3& velocity) const;
    ISimable* GetSimable() const;
    bool HasPursuit() const;
    bool IsRacer() const;
};
}
