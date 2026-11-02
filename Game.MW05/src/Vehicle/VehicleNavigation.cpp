#include <NFSMODSDK/Game.MW05/Vehicle/VehicleNavigation.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Audio/SoundAIAbi.h>

namespace NFSMODSDK::MW05
{
VehicleNavigation VehicleNavigation::Find(const IVehicle& vehicle)
{
    return VehicleNavigation(
        static_cast<native::VehicleNavigation*>(vehicle.FindInterface(MW05::abi::SoundAI::NavigationHandle))
    );
}

RoadNavigationCursor VehicleNavigation::GetRoadNavigation() const
{
    using Get = native::RoadNavigation*(NFSMOD_THISCALL*)(native::VehicleNavigation*);
    const auto get = GameMemory::GetExecutableVirtualFunction<Get>(m_object, MW05::abi::SoundAI::NavigationRoadNavSlot);
    return RoadNavigationCursor(
        get && reinterpret_cast<std::uintptr_t>(get) != GameMemory::Rebase(MW05::address::function::PureCall)
            ? get(m_object)
            : nullptr
    );
}
} // namespace NFSMODSDK::MW05
