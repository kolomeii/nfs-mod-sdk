#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>

#include <array>
#include <cstddef>

namespace NFSMODSDK::MW05
{
// Local snapshot of the native All vehicle bucket, including loading cars.
// Borrowed identities: use within the current callback, never across world loading.
class VehicleList final
{
public:
    static constexpr std::size_t Capacity = 512;
    static VehicleList Capture();

    bool IsValid() const
    {
        return m_valid;
    }

    int GetCount() const
    {
        return m_count;
    }

    native::IVehicle* GetIdentity(int index) const;
    IVehicle GetVehicle(int index) const;
    IVehicle Find(native::IVehicle* identity) const;

private:
    std::array<native::IVehicle*, Capacity> m_vehicles{};
    int m_count = 0;
    bool m_valid = false;
};
} // namespace NFSMODSDK::MW05
