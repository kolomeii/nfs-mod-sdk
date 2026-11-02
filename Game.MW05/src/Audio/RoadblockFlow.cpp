#include <NFSMODSDK/Game.MW05/Audio/RoadblockFlow.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>

namespace NFSMODSDK::MW05
{
bool RoadblockFlow::IsReadable() const
{
    return GameMemory::IsReadable(m_object, MW05::layout::RoadblockFlowFlags + sizeof(std::uint32_t));
}

bool RoadblockFlow::CanUpdate() const
{
    if (!IsReadable())
    {
        return false;
    }
    auto** table = *reinterpret_cast<void***>(m_object);
    return table == reinterpret_cast<void**>(GameMemory::Rebase(MW05::address::vtable::RoadblockFlow)) &&
           GameMemory::IsReadable(table + MW05::slot::RoadblockFlowUpdate, sizeof(void*)) && table[
               MW05::slot::RoadblockFlowUpdate] == reinterpret_cast<void*>(GameMemory::Rebase(
               MW05::address::function::SoundAiRoadblockFlowUpdate
           )) && GameMemory::MatchesCode(
               MW05::address::function::SoundAiRoadblockFlowUpdate,
               MW05::profile::kExpectedSoundAiRoadblockFlowUpdatePrologue
           );
}

std::uint32_t RoadblockFlow::GetFlags() const
{
    return MW05::GetField<std::uint32_t>(m_object, MW05::layout::RoadblockFlowFlags);
}

void RoadblockFlow::Update() const
{
    using Call = void(NFSMOD_THISCALL*)(native::RoadblockFlow*);
    GameMemory::GetVirtualFunction<Call>(m_object, MW05::slot::RoadblockFlowUpdate)(m_object);
}

void RoadblockFlow::MarkRequestReported() const
{
    MW05::GetField<std::uint32_t>(m_object, MW05::layout::RoadblockFlowFlags) |=
        MW05::layout::RoadblockFlowRequestReported;
}

bool StrategyFlow::ReadStage(int& stage) const
{
    if (!GameMemory::IsReadable(m_object, MW05::layout::StrategyFlowStage + sizeof(int)))
    {
        return false;
    }
    stage = MW05::GetField<int>(m_object, MW05::layout::StrategyFlowStage);
    return true;
}
} // namespace NFSMODSDK::MW05
