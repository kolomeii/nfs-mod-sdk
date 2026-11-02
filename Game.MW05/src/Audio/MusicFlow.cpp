#include <NFSMODSDK/Game.MW05/Audio/MusicFlow.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>

namespace NFSMODSDK::MW05
{
bool MusicFlow::IsValid() const
{
    if (!GameMemory::IsReadable(m_object, MW05::layout::MusicFlowMode + sizeof(std::uint32_t)))
    {
        return false;
    }

    auto** table = *reinterpret_cast<void***>(m_object);
    if (table != reinterpret_cast<void**>(GameMemory::Rebase(MW05::address::vtable::MusicFlow)) || !
        GameMemory::IsReadable(table + MW05::slot::MusicFlowLastValidatedSlot, sizeof(void*)))
    {
        return false;
    }

    const int mode = MW05::GetField<int>(m_object, MW05::layout::MusicFlowMode);
    const int track = MW05::GetField<int>(m_object, MW05::layout::MusicFlowTrack);
    return mode >= MW05::layout::MusicFlowModeStopped && mode <= MW05::layout::MusicFlowModeLicensed && track >= 0 &&
           track < MW05::music_flow::TrackCount && table[MW05::slot::MusicFlowStartInteractive] == reinterpret_cast<void
               *>(GameMemory::Rebase(MW05::address::function::MusicFlowStartInteractive));
}

int MusicFlow::GetMode() const
{
    return IsValid() ? MW05::GetField<int>(m_object, MW05::layout::MusicFlowMode) : -1;
}


std::uint32_t MusicFlow::GetCurrentEvent() const
{
    return MW05::GetField<std::uint32_t>(m_object, MW05::layout::MusicFlowCurrentEvent);
}

std::uint32_t MusicFlow::GetPreviousEvent() const
{
    return MW05::GetField<std::uint32_t>(m_object, MW05::layout::MusicFlowPreviousEvent);
}

void MusicFlow::ClearCurrentEvent() const
{
    MW05::GetField<std::uint32_t>(m_object, MW05::layout::MusicFlowCurrentEvent) = 0;
}

std::int8_t MusicFlow::GetControl() const
{
    return MW05::GetField<std::int8_t>(m_object, MW05::layout::MusicFlowControl);
}

std::int8_t MusicFlow::GetPreviousControl() const
{
    return MW05::GetField<std::int8_t>(m_object, MW05::layout::MusicFlowPreviousControl);
}

int MusicFlow::GetCurrentSlotState() const
{
    if (!IsValid())
    {
        return -1;
    }

    const int slot = MW05::GetField<int>(m_object, MW05::layout::MusicFlowCurrentSlot);
    if (slot < 0 || slot >= MW05::music_flow::SlotCount)
    {
        return -1;
    }
    return MW05::GetField<int>(
        m_object,
        static_cast<std::size_t>(slot) * MW05::layout::MusicFlowSlotStride + MW05::layout::MusicFlowSlotState
    );
}

bool MusicFlow::TryStartPursuitMusic() const
{
    if (!IsValid() || !GameMemory::MatchesCode(
            MW05::address::function::MusicFlowTryStartPursuitMusic,
            MW05::profile::kExpectedMusicFlowTryStartPursuitPrologue
        ))
    {
        return false;
    }
    using Start = bool(NFSMOD_THISCALL*)(native::MusicFlow*);
    return GameMemory::GetRebasedFunction<Start>(MW05::address::function::MusicFlowTryStartPursuitMusic)(m_object);
}

bool MusicFlow::StartInteractive(std::uint32_t event) const
{
    if (!IsValid() || !GameMemory::MatchesCode(
            MW05::address::function::MusicFlowStartInteractive,
            MW05::profile::kExpectedMusicFlowStartInteractivePrologue
        ))
    {
        return false;
    }
    using Start = void(NFSMOD_THISCALL*)(native::MusicFlow*, std::uint32_t);
    GameMemory::GetRebasedFunction<Start>(MW05::address::function::MusicFlowStartInteractive)(m_object, event);
    return true;
}

bool MusicFlow::StartLicensed(std::uint32_t event) const
{
    if (!IsValid() || !GameMemory::MatchesCode(
            MW05::address::function::MusicFlowStartLicensed,
            MW05::profile::kExpectedMusicFlowStartLicensedPrologue
        ))
    {
        return false;
    }
    using Start = void(NFSMOD_THISCALL*)(native::MusicFlow*, std::uint32_t);
    GameMemory::GetRebasedFunction<Start>(MW05::address::function::MusicFlowStartLicensed)(m_object, event);
    return true;
}

bool MusicFlow::StopInteractive(StopFunction original) const
{
    if (!IsValid())
    {
        return false;
    }
    if (!original)
    {
        if (!GameMemory::MatchesCode(
            MW05::address::function::MusicFlowStopInteractive,
            MW05::profile::kExpectedMusicFlowStopInteractivePrologue
        ))
        {
            return false;
        }
        original = GameMemory::GetRebasedFunction<StopFunction>(MW05::address::function::MusicFlowStopInteractive);
    }
    original(m_object);
    return true;
}
} // namespace NFSMODSDK::MW05
