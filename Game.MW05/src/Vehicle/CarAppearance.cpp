#include <NFSMODSDK/Game.MW05/Vehicle/CarAppearance.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleCustomizationFunctionsAbi.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::VehicleCustomization;

void CarAppearance::Initialize(int type) const
{
    MW05::abi::vehicle_customization::functions::InitializeRide(m_object, type, 2, 0, 0);
}

void CarAppearance::RandomizeParts() const
{
    MW05::abi::vehicle_customization::functions::RandomizeParts(m_object);
}

void CarAppearance::RandomizePaint() const
{
    MW05::abi::vehicle_customization::functions::RandomizePaint(m_object);
}

bool CarAppearance::ReadCarType(int& type) const
{
    type = Profile::InvalidCarType;
    if (!GameMemory::IsReadable(m_object, Profile::RideSize))
    {
        return false;
    }
    type = MW05::GetField<int>(m_object, Profile::RideCarType);
    return type >= 0 && type < Profile::InvalidCarType;
}

bool CarAppearance::ReadPart(std::size_t slot, const native::CarPart*& part) const
{
    part = nullptr;
    if (slot >= Profile::PartSlotCount || !GameMemory::IsReadable(m_object, Profile::RideSize) || !
        GameMemory::MatchesCode(Profile::GetRidePart, Profile::GetRidePartSignature))
    {
        return false;
    }
    part = MW05::abi::vehicle_customization::functions::GetRidePart(m_object, static_cast<unsigned>(slot));
    return true;
}

} // namespace NFSMODSDK::MW05
