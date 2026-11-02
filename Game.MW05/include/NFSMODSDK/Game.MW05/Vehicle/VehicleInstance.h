#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>
#include <NFSMODSDK/Game.MW05/Pursuit/Perpetrator.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Helicopter.h>

namespace NFSMODSDK::MW05
{
// Borrowed interfaces captured together from one vehicle. Does not extend native
// lifetime: persistent users must keep their existing world/lifecycle guards.
class CVehicle final
{
public:
    CVehicle() = default;
    explicit CVehicle(native::IVehicle* vehicle);
    static CVehicle CreateFromSimable(native::ISimable* simable);

    // A captured binding, not a guarantee that a retired native object is alive.
    bool IsValid() const;
    bool IsSame(const CVehicle& other) const;
    native::IVehicle* GetNativeVehicle() const { return m_pVehicle; }
    native::ISimable* GetNativeSimable() const { return m_pSimable; }
    MW05::IVehicleAI GetAI() const { return GetVehicle().GetAIVehiclePtr(); }
    CHelicopter GetHelicopter() const;
    // Names are borrowed from the native vehicle and retain its lifetime.
    const char* GetVehicleName() const { return GetVehicle().GetVehicleName(); }
    const char* GetDisplayName(IVehicle::FindTextFunction findText) const { return GetVehicle().GetDisplayName(findText); }
    bool TryGetPosition(Vector3& position) const;
    bool ComputeHeading(Vector3& heading) const { return GetVehicle().ComputeHeading(heading); }
    bool GetPerformance(MW05::VehiclePerformance& performance) const { return GetVehicle().GetPerformance(performance); }
    bool IsPoliceVehicle() const { return GetVehicle().IsPoliceVehicle(); }
    MW05::IPerpetrator GetPerpetrator() const;

    bool IsActive() const { return GetVehicle().IsActive(); }
    bool IsDestroyed() const { return GetVehicle().IsDestroyed(); }
    float GetAbsoluteSpeed() const { return GetVehicle().GetAbsoluteSpeed(); }
    bool RequestDespawn() const { return GetSimable().RequestDespawn(); }

private:
    MW05::IVehicle GetVehicle() const { return MW05::IVehicle(m_pVehicle); }
    MW05::ISimable GetSimable() const { return MW05::ISimable(m_pSimable); }
    native::ISimable* m_pSimable = nullptr;
    native::IVehicle* m_pVehicle = nullptr;
};
} // namespace NFSMODSDK::MW05
