#include <NFSMODSDK/Game.MW05/Vehicle/Spikeable.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Race/RacerTireDamageAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::RacerTireDamage;

ISpikeable ISpikeable::Find(const IVehicle& vehicle)
{
    return ISpikeable(static_cast<native::ISpikeable*>(vehicle.FindInterface(Profile::SpikeableHandle)));
}

bool ISpikeable::ReadTireDamage(unsigned wheel, unsigned char& state) const
{
    using Get = unsigned char(NFSMOD_THISCALL*)(native::ISpikeable*, unsigned);
    const auto get = GameMemory::GetExecutableVirtualFunction<Get>(m_object, Profile::DamageSlot);
    if (wheel >= Profile::WheelCount || reinterpret_cast<std::uintptr_t>(get) !=
        GameMemory::Rebase(Profile::GetTireDamage) || !GameMemory::MatchesCode(
            Profile::GetTireDamage,
            Profile::GetTireDamageSignature
        ))
    {
        return false;
    }
    state = get(m_object, wheel);
    return true;
}

bool ISpikeable::HasDamagedTires() const
{
    unsigned mask = 0;
    return ReadDamageMask(mask) && mask != 0;
}

bool ISpikeable::ReadDamageMask(unsigned& mask) const
{
    mask = 0;
    unsigned result = 0;
    for (unsigned wheel = 0; wheel < Profile::WheelCount; ++wheel)
    {
        unsigned char state = 0;
        if (!ReadTireDamage(wheel, state))
        {
            return false;
        }
        if (state != 0)
        {
            result |= 1u << wheel;
        }
    }
    mask = result;
    return true;
}
} // namespace NFSMODSDK::MW05
