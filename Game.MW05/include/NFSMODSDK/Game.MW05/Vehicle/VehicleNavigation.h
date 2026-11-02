#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/World/RoadNavigationCursor.h>

namespace NFSMODSDK::MW05
{
class IVehicle;

class VehicleNavigation final
{
public:
    static VehicleNavigation Find(const IVehicle& vehicle);
    RoadNavigationCursor GetRoadNavigation() const;

private:
    explicit VehicleNavigation(native::VehicleNavigation* object) :
        m_object(object)
    {
    }

    native::VehicleNavigation* m_object;
};
} // namespace NFSMODSDK::MW05
