#include <NFSMODSDK/Game.MW05/Physics/RigidVehicle.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>
#include <NFSMODSDK/Game.MW05/Race/RacerRecoveryAbi.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
IRigidVehicle IRigidVehicle::Find(const IVehicle& vehicle)
{
    return IRigidVehicle(
        static_cast<native::IRigidVehicle*>(vehicle.FindInterface(MW05::abi::RacerRecovery::RigidVehicleHandle))
    );
}

bool IRigidVehicle::ReadInvulnerability(int& state) const
{
    using Get = int(NFSMOD_THISCALL*)(native::IRigidVehicle*);
    const auto get = GameMemory::GetExecutableVirtualFunction<Get>(
        m_object,
        MW05::abi::RacerRecovery::GetInvulnerabilitySlot
    );
    if (!get)
    {
        return false;
    }
    state = get(m_object);
    return true;
}
} // namespace NFSMODSDK::MW05
