#pragma once
#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>

namespace NFSMODSDK::MW05
{
// Borrowed vehicle; streaming and world teardown retain ownership.
class RacerVehicle final
{
public:
    explicit RacerVehicle(IVehicle vehicle) :
        m_vehicle(vehicle)
    {
    }

    static bool IsAvailable();
    bool CanQueryLoading() const;
    bool IsLoading() const;
    bool Deactivate() const;
    bool PrepareForPlacement() const;
    bool PlaceAndStart(const Vector3& position, const Vector3& heading, float speed) const;

private:
    IVehicle m_vehicle;
};
} // namespace NFSMODSDK::MW05
