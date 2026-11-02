#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleInstance.h>
#include <NFSMODSDK/Game.MW05/Vehicle/HelicopterAbi.h>

namespace NFSMODSDK::MW05
{
CVehicle::CVehicle(native::IVehicle* vehicle)
{
    const MW05::IVehicle view(vehicle);
    const auto simable = view.GetSimable().GetNativeObject();
    if (simable)
    {
        m_pVehicle = vehicle;
        m_pSimable = simable;
    }
}

CVehicle CVehicle::CreateFromSimable(native::ISimable* simable)
{
    const CVehicle vehicle(MW05::ISimable(simable).GetVehicle().GetNativeObject());
    return vehicle.GetNativeSimable() == simable ? vehicle : CVehicle{};
}

bool CVehicle::IsValid() const
{
    return m_pVehicle && m_pSimable;
}

bool CVehicle::IsSame(const CVehicle& other) const
{
    return m_pVehicle == other.m_pVehicle && m_pSimable == other.m_pSimable;
}

bool CVehicle::TryGetPosition(Vector3& position) const
{
    const auto* nativePosition = GetVehicle().GetPosition();
    if (!nativePosition)
    {
        return false;
    }
    position = *nativePosition;
    return true;
}

MW05::IPerpetrator CVehicle::GetPerpetrator() const
{
    return MW05::IPerpetrator::Find(GetVehicle());
}

CHelicopter CVehicle::GetHelicopter() const
{
    return CHelicopter(static_cast<native::IAIHelicopter*>(
        GetVehicle().FindInterface(MW05::abi::HelicopterInterfaceHandle)));
}
} // namespace NFSMODSDK::MW05
