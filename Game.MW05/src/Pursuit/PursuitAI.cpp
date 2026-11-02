#include <NFSMODSDK/Game.MW05/Pursuit/PursuitAI.h>

#include <NFSMODSDK/Game.MW05/Layouts.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleAbi.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>

#include <cstdint>

namespace NFSMODSDK::MW05
{
IPursuitAI::NativeType* IPursuitAI::GetNativeObject() const
{
    return m_object;
}

IVehicleAI IPursuitAI::GetVehicleAI() const
{
    return IVehicleAI(
        m_object
            ? reinterpret_cast<native::IVehicleAI*>(
                reinterpret_cast<std::uint8_t*>(m_object) - MW05::layout::AiCopPursuitInterfaceDelta)
            : nullptr
    );
}

AICommandResult IPursuitAI::StartPatrol() const
{
    if (!GameMemory::IsReadable(m_object))
    {
        return AICommandResult::InvalidUnit;
    }
    if (!GetVehicleAI().IsPoliceCar() || !GameMemory::MatchesCode(
            MW05::address::function::StartPolicePatrol, MW05::abi::Vehicle::StartPatrolSignature))
    {
        return AICommandResult::Unsupported;
    }
    // This changes local behavior. Removal from the shared pursuit remains
    // the responsibility of the existing assignment/cleanup controller.
    using Function = void(NFSMOD_THISCALL*)(NativeType*);
    GameMemory::GetRebasedFunction<Function>(MW05::address::function::StartPolicePatrol)(m_object);
    return AICommandResult::Submitted;
}

AICommandResult IPursuitAI::StartPursuit(
    const CAITarget& target, native::ISimable* protectedSimable, StartPursuitFunction original) const
{
    if (!GameMemory::IsReadable(m_object))
    {
        return AICommandResult::InvalidUnit;
    }
    const auto ai = GetVehicleAI();
    if (!ai.IsPoliceCar())
    {
        return AICommandResult::Unsupported;
    }
    const auto unit = ai.GetVehicle();
    if (!unit.IsValid() || !unit.IsActive() || unit.IsDestroyed())
    {
        return AICommandResult::InvalidUnit;
    }
    if (target.GetKind() != AITargetKind::Object)
    {
        return AICommandResult::InvalidTarget;
    }
    auto* simable = target.GetSimable();
    // Calling the original must preserve the detour's protection of this simable.
    if (protectedSimable && protectedSimable == simable)
    {
        return AICommandResult::InvalidTarget;
    }
    const auto offender = ISimable(simable).GetVehicle();
    if (!offender.IsValid() || !offender.IsActive() || offender.IsDestroyed() ||
        !offender.IsRacer() || offender.GetNativeObject() == unit.GetNativeObject())
    {
        return AICommandResult::InvalidTarget;
    }
    const auto pursuit = ai.GetPursuit();
    if (!pursuit.IsValid() || pursuit.GetTargetSimable() != simable ||
        pursuit.GetPursuitStatus() == PursuitStatus::Unknown ||
        IsCompletedPursuit(pursuit.GetPursuitStatus(), pursuit.IsPerpBusted()))
    {
        return AICommandResult::InvalidContext;
    }

    bool participant = false;
    // A local pursuit pointer alone does not prove native membership.
    for (int index = 0; index < MW05::layout::PursuitPoliceCapacity; ++index)
    {
        if (pursuit.GetCopVehicle(index) == unit.GetNativeObject())
        {
            participant = true;
            break;
        }
    }
    if (!participant)
    {
        return AICommandResult::InvalidContext;
    }

    // Installation validates the entry before publishing its original. Do not
    // check the overwritten prologue or re-enter the detour when it is active.
    auto function = original;
    if (!function && GameMemory::MatchesCode(
            MW05::address::function::StartAiCopPursuit, MW05::profile::kExpectedStartCopPursuitPrologue))
    {
        function = GameMemory::GetRebasedFunction<StartPursuitFunction>(MW05::address::function::StartAiCopPursuit);
    }
    if (!function || !GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(function)))
    {
        return AICommandResult::Unsupported;
    }
    function(m_object, target.GetNativeObject(), simable);
    return AICommandResult::Submitted;
}
} // namespace NFSMODSDK::MW05
