#include <NFSMODSDK/Game.MW05/Audio/SetupFlow.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Audio/SoundAIAbi.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>

namespace NFSMODSDK::MW05
{
bool SetupFlow::IsValid() const
{
    return GameMemory::IsReadable(m_object, MW05::layout::SetupFlowReportingUnit + sizeof(std::int16_t)) && *
           reinterpret_cast<void***>(m_object) == reinterpret_cast<void**>(
               GameMemory::Rebase(MW05::address::vtable::SetupFlow)) && GameMemory::MatchesCode(
               MW05::address::function::SoundAiSetupFlowUpdate,
               MW05::profile::kExpectedSoundAiSetupFlowUpdatePrologue
           );
}

bool SetupFlow::CanReset() const
{
    using Profile = MW05::abi::SoundAI;
    if (!GameMemory::IsReadable(m_object, MW05::layout::SetupFlowSize))
    {
        return false;
    }
    auto** table = *reinterpret_cast<void***>(m_object);
    return table == reinterpret_cast<void**>(GameMemory::Rebase(MW05::address::vtable::SetupFlow)) &&
           GameMemory::IsReadable(table, MW05::slot::FlowVirtualCount * sizeof(void*)) && table[MW05::slot::FlowReset]
           == reinterpret_cast<void*>(GameMemory::Rebase(MW05::address::function::SetupFlowReset)) && table[
               MW05::slot::FlowSetState] == reinterpret_cast<void*>(
               GameMemory::Rebase(MW05::address::function::FlowSetState)) && GameMemory::MatchesCode(
               MW05::address::function::SetupFlowReset,
               Profile::SetupFlowResetSignature
           ) && GameMemory::MatchesCode(MW05::address::function::FlowSetState, Profile::FlowSetStateSignature);
}

void SetupFlow::Reset() const
{
    using Call = void(NFSMOD_THISCALL*)(native::SetupFlow*);
    GameMemory::GetVirtualFunction<Call>(m_object, MW05::slot::FlowReset)(m_object);
}

void SetupFlow::SetType(int type) const
{
    MW05::GetField<int>(m_object, MW05::layout::SetupFlowType) = type;
}

void SetupFlow::ClearExchangeFlags() const
{
    MW05::GetField<std::uint8_t>(m_object, MW05::layout::SetupFlowFlag18) = 0;
    MW05::GetField<std::uint8_t>(m_object, MW05::layout::SetupFlowFlag19) = 0;
}

void SetupFlow::SetState(int state) const
{
    using Call = void(NFSMOD_THISCALL*)(native::SetupFlow*, int);
    GameMemory::GetVirtualFunction<Call>(m_object, MW05::slot::FlowSetState)(m_object, state);
}

int SetupFlow::GetState() const
{
    return MW05::GetField<int>(m_object, MW05::layout::SetupFlowState);
}

int SetupFlow::GetStage() const
{
    return MW05::GetField<int>(m_object, MW05::layout::SetupFlowStage);
}

void SetupFlow::SetReportingUnit(std::int16_t unit) const
{
    MW05::GetField<std::int16_t>(m_object, MW05::layout::SetupFlowReportingUnit) = unit;
}

void SetupFlow::SetStage(int stage) const
{
    MW05::GetField<int>(m_object, MW05::layout::SetupFlowStage) = stage;
}

bool EAXDispatch::IsValid() const
{
    return GameMemory::IsReadable(m_object, sizeof(void*)) && *reinterpret_cast<void***>(m_object) == reinterpret_cast<
               void**>(GameMemory::Rebase(MW05::address::vtable::EaxDispatch));
}

void EAXDispatch::AcknowledgePursuit() const
{
    using Call = void(NFSMOD_THISCALL*)(native::SpeechDispatcher*);
    GameMemory::GetRebasedFunction<Call>(MW05::address::function::EaxDispatchAcknowledgePursuit)(m_object);
}

bool EAXDispatch::CanReplyRoadblock() const
{
    return IsValid() && GameMemory::MatchesCode(
        MW05::address::function::EaxDispatchRoadblockReply,
        MW05::profile::kExpectedEaxDispatchRoadblockReplyPrologue);
}

void EAXDispatch::ReplyRoadblock(native::EAXCop* actor, bool pending) const
{
    // 71B06B/71B0E4: reporting cop, pending-placement selector, native subtype.
    // 717740 consumes three arguments (ret 0xC), and reads location from actor.
    using Call = void(NFSMOD_THISCALL*)(native::SpeechDispatcher*, native::EAXCop*, bool, int);
    GameMemory::GetRebasedFunction<Call>(MW05::address::function::EaxDispatchRoadblockReply)(
        m_object, actor, pending, 0);
}
} // namespace NFSMODSDK::MW05
