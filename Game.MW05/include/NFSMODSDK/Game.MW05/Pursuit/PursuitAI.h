#pragma once

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/AI/AICommandResult.h>

namespace NFSMODSDK::MW05
{
class IVehicleAI;
class CAITarget;

// IPursuitAI is a secondary AICopCar interface, distinct from IVehicleAI.
// Keep the supported-build interface adjustment and native StartPursuit ABI here.
class IPursuitAI final
{
public:
    using NativeType = native::IPursuitAI;
    using StartPursuitFunction = void(NFSMOD_THISCALL*)(NativeType*, native::AITarget*, native::ISimable*);

    explicit IPursuitAI(NativeType* object = nullptr) :
        m_object(object)
    {
    }

    NativeType* GetNativeObject() const;
    IVehicleAI GetVehicleAI() const;
    // Simulation-thread transitions for verified cop cars. The caller owns
    // removal from the old pursuit before Patrol. StartPursuit requires that
    // the native manager has already attached this unit to the target's pursuit.
    AICommandResult StartPatrol() const;
    // The caller checks the world and names a simable that must never be targeted, such as a
    // police-role player. original is the detour's published original, when one is installed.
    AICommandResult StartPursuit(const CAITarget& target, native::ISimable* protectedSimable, StartPursuitFunction original) const;

private:
    NativeType* m_object = nullptr;
};
} // namespace NFSMODSDK::MW05
