#include <NFSMODSDK/Game.MW05/Pursuit/Perpetrator.h>

#include <cmath>
#include <cstdint>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>

namespace NFSMODSDK::MW05
{
namespace
{
constexpr float kHeatUpdateTolerance = 0.01f;

using TGetHeat = float(NFSMOD_THISCALL*)(native::IPerpetrator*);
using TSetHeat = void(NFSMOD_THISCALL*)(native::IPerpetrator*, float);
template <typename Profile>
using TGetProfile = Profile*(NFSMOD_THISCALL*)(native::IPerpetrator*);
} // namespace

IPerpetrator::IPerpetrator() = default;

IPerpetrator::IPerpetrator(NativeType* pNativePerpetrator) :
    m_pNativePerpetrator(pNativePerpetrator)
{
}

IPerpetrator IPerpetrator::Find(const IVehicle& vehicle)
{
    return IPerpetrator(vehicle.GetPerpetrator());
}

bool IPerpetrator::IsValid() const
{
    return GameMemory::IsReadable(m_pNativePerpetrator) && GameMemory::GetExecutableVirtualFunction<TGetHeat>(
               m_pNativePerpetrator,
               MW05::slot::PerpetratorGetHeat
           ) && GameMemory::GetExecutableVirtualFunction<TSetHeat>(m_pNativePerpetrator, MW05::slot::PerpetratorSetHeat);
}

IPerpetrator::NativeType* IPerpetrator::GetNativeObject() const
{
    return IsValid() ? m_pNativePerpetrator : nullptr;
}

float IPerpetrator::GetHeat() const
{
    const auto getHeat = GameMemory::GetExecutableVirtualFunction<TGetHeat>(
        m_pNativePerpetrator,
        MW05::slot::PerpetratorGetHeat
    );
    if (!getHeat)
    {
        return 0.0f;
    }
    const float heat = getHeat(m_pNativePerpetrator);
    return std::isfinite(heat) ? heat : 0.0f;
}

bool IPerpetrator::SetHeat(float fHeat) const
{
    if (!std::isfinite(fHeat) || fHeat < 1.0f)
    {
        return false;
    }
    const auto setHeat = GameMemory::GetExecutableVirtualFunction<TSetHeat>(
        m_pNativePerpetrator,
        MW05::slot::PerpetratorSetHeat
    );
    if (!setHeat)
    {
        return false;
    }

    setHeat(m_pNativePerpetrator, fHeat);
    const float applied = GetHeat();
    return std::isfinite(applied) && std::fabs(applied - fHeat) < kHeatUpdateTolerance && HasPursuitProfiles();
}

native::Attrib::Gen::pursuitescalation* IPerpetrator::GetEscalationProfile() const
{
    const auto getProfile = GameMemory::GetExecutableVirtualFunction<TGetProfile<native::Attrib::Gen::pursuitescalation>>(
        m_pNativePerpetrator,
        MW05::slot::PerpetratorEscalationProfile
    );
    return getProfile ? getProfile(m_pNativePerpetrator) : nullptr;
}

native::Attrib::Gen::pursuitlevels* IPerpetrator::GetLevelProfile() const
{
    const auto getProfile = GameMemory::GetExecutableVirtualFunction<TGetProfile<native::Attrib::Gen::pursuitlevels>>(
        m_pNativePerpetrator,
        MW05::slot::PerpetratorLevelProfile
    );
    return getProfile ? getProfile(m_pNativePerpetrator) : nullptr;
}

native::Attrib::Gen::pursuitsupport* IPerpetrator::GetSupportProfile() const
{
    const auto getProfile = GameMemory::GetExecutableVirtualFunction<TGetProfile<native::Attrib::Gen::pursuitsupport>>(
        m_pNativePerpetrator,
        MW05::slot::PerpetratorSupportProfile
    );
    return getProfile ? getProfile(m_pNativePerpetrator) : nullptr;
}

bool IPerpetrator::HasPursuitProfiles() const
{
    return GetEscalationProfile() && GetLevelProfile() && GetSupportProfile();
}
} // namespace NFSMODSDK::MW05
