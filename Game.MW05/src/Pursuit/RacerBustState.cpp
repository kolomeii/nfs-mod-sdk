#include <NFSMODSDK/Game.MW05/Pursuit/RacerBustState.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <limits>

namespace NFSMODSDK::MW05
{
namespace
{
using ReadyFn = bool(NFSMOD_THISCALL*)(void*);
using CommitFn = void(NFSMOD_THISCALL*)(void*);
} // namespace
IRacerBustState IRacerBustState::Find(const IVehicle& vehicle)
{
    IRacerBustState result;
    result.m_object = vehicle.FindInterface(MW05::address::function::GetRacerBustStateInterfaceHandle);
    return result;
}

bool IRacerBustState::IsValid() const
{
    return GameMemory::IsReadable(m_object, MW05::layout::RacerBustStateProgress + sizeof(float)) && *static_cast<void*
               *>(m_object) == reinterpret_cast<void*>(GameMemory::Rebase(
               MW05::address::vtable::RacerBustStateInterface
           ));
}

bool IRacerBustState::CanCommit() const
{
    return IsValid() && GameMemory::GetExecutableVirtualFunction<ReadyFn>(m_object, MW05::slot::RacerBustStateReady) &&
           GameMemory::GetExecutableVirtualFunction<CommitFn>(m_object, MW05::slot::RacerBustStateCommit);
}

bool IRacerBustState::IsReady() const
{
    const auto ready = IsValid()
                           ? GameMemory::GetExecutableVirtualFunction<ReadyFn>(m_object, MW05::slot::RacerBustStateReady)
                           : nullptr;
    return ready && ready(m_object);
}

bool IRacerBustState::Commit() const
{
    const auto commit = IsValid()
                            ? GameMemory::GetExecutableVirtualFunction<CommitFn>(
                                m_object,
                                MW05::slot::RacerBustStateCommit
                            )
                            : nullptr;
    if (!commit)
    {
        return false;
    }
    commit(m_object);
    return true;
}

float IRacerBustState::GetProgress() const
{
    return IsValid()
               ? MW05::GetField<float>(m_object, MW05::layout::RacerBustStateProgress)
               : std::numeric_limits<float>::quiet_NaN();
}

bool IRacerBustState::SetProgress(float progress) const
{
    if (!IsValid())
    {
        return false;
    }
    MW05::GetField<float>(m_object, MW05::layout::RacerBustStateProgress) = progress;
    return true;
}
} // namespace NFSMODSDK::MW05
