#include <NFSMODSDK/Game.MW05/Physics/VehicleEvents.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Audio/PoliceRadioObserversAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::PoliceRadioObservers;

bool CollisionEvent::ReadParticipants(std::uint32_t& first, std::uint32_t& second) const
{
    if (!GameMemory::IsReadable(m_event, 0x50))
    {
        return false;
    }
    first = MW05::GetField<std::uint32_t>(m_event, Profile::CollisionFirstSimable);
    second = MW05::GetField<std::uint32_t>(m_event, Profile::CollisionSecondSimable);
    return true;
}

bool TireDamageEvent::ReadSimableHandle(std::uint32_t& handle) const
{
    if (!GameMemory::IsReadable(m_event, Profile::TireEventSimable + sizeof(handle)))
    {
        return false;
    }
    handle = MW05::GetField<std::uint32_t>(m_event, Profile::TireEventSimable);
    return true;
}
} // namespace NFSMODSDK::MW05
