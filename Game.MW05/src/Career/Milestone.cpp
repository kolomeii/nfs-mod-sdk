#include <NFSMODSDK/Game.MW05/Career/Milestone.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Career/MilestoneMenuAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::MilestoneMenu;

bool GMilestone::IsValid() const
{
    return GameMemory::IsReadable(m_object, Profile::MilestoneSize);
}

unsigned GMilestone::GetOpponentBin() const
{
    // 5DDA70 compares the record's WORD at +0A with the requested rival.
    return IsValid() ? MW05::GetField<std::uint16_t>(m_object, Profile::MilestoneBin) : 0u;
}

std::uint32_t GMilestone::GetEventKey() const
{
    if (!IsValid() || !GameMemory::MatchesCode(Profile::MilestoneEvent, Profile::MilestoneEventSignature))
    {
        return 0u;
    }
    // 5E5640: ECX=GMilestone, no stack arguments, result in EAX (ret).
    using GetEvent = std::uint32_t(NFSMOD_THISCALL*)(NativeType*);
    return GameMemory::GetRebasedFunction<GetEvent>(Profile::MilestoneEvent)(m_object);
}
} // namespace NFSMODSDK::MW05
