#pragma once

#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
class IVehicle;

// Non-owning view over the target-specific IPerpetrator secondary interface.
// Heat is authoritative here; GRacerInfo::mSavedHeatLevel is only a snapshot.
class IPerpetrator final
{
public:
    using NativeType = native::IPerpetrator;
    IPerpetrator();
    explicit IPerpetrator(NativeType* pNativePerpetrator);

    static IPerpetrator Find(const IVehicle& vehicle);

    bool IsValid() const;
    NativeType* GetNativeObject() const;
    float GetHeat() const;
    bool SetHeat(float fHeat) const;
    native::Attrib::Gen::pursuitescalation* GetEscalationProfile() const;
    native::Attrib::Gen::pursuitlevels* GetLevelProfile() const;
    native::Attrib::Gen::pursuitsupport* GetSupportProfile() const;
    bool HasPursuitProfiles() const;

private:
    NativeType* m_pNativePerpetrator = nullptr;
};
} // namespace NFSMODSDK::MW05
