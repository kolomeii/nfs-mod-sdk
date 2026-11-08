#include <NFSMODSDK/Game.MW05/Career/GameManager.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Career/MilestoneMenuAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::MilestoneMenu;

GManager GManager::Get()
{
    GManager result;
    auto** slot = reinterpret_cast<native::GManager**>(GameMemory::Rebase(Profile::Career));
    if (GameMemory::IsReadable(slot) && GameMemory::IsReadable(*slot, Profile::CareerExtent))
    {
        result.m_career = *slot;
    }
    return result;
}

unsigned GManager::GetMilestoneCount() const
{
    if (!GameMemory::IsReadable(m_career, Profile::CareerExtent))
    {
        return 0u;
    }
    const auto count = MW05::GetField<unsigned>(m_career, Profile::MilestoneCount);
    const auto* records = MW05::GetField<const void*>(m_career, Profile::MilestoneRecords);
    return count && count <= 4096u && GameMemory::IsReadable(records, count * Profile::MilestoneSize) ? count : 0u;
}

GMilestone GManager::GetMilestone(unsigned index) const
{
    if (index >= GetMilestoneCount())
    {
        return GMilestone{};
    }
    auto* records = MW05::GetField<std::uint8_t*>(m_career, Profile::MilestoneRecords);
    return GMilestone(reinterpret_cast<native::GMilestone*>(records + index * Profile::MilestoneSize));
}

bool GManager::GetEventMapLocation(std::uint32_t event, float (&position)[2], std::uint32_t& district) const
{
    if (!event || !GameMemory::IsReadable(m_career, Profile::CareerExtent) || !GameMemory::MatchesCode(
            Profile::EventMapLocation,
            Profile::EventMapLocationSignature
        ))
    {
        return false;
    }
    using GetLocation = bool(NFSMOD_THISCALL*)(void*, std::uint32_t, float*, std::uint32_t*);
    return GameMemory::GetRebasedFunction<GetLocation>(Profile::EventMapLocation)(m_career, event, position, &district);
}

std::uint32_t GManager::GetBountyEvent(unsigned index) const
{
    if (!GameMemory::IsReadable(m_career, Profile::CareerExtent) || !GameMemory::MatchesCode(
            Profile::BountyEvent,
            Profile::BountyEventSignature
        ))
    {
        return 0u;
    }
    using GetEvent = std::uint32_t(NFSMOD_THISCALL*)(native::GManager*, unsigned);
    return GameMemory::GetRebasedFunction<GetEvent>(Profile::BountyEvent)(m_career, index);
}

bool GManager::RelocateToEvent(std::uint32_t event, bool startPursuit) const
{
    if (!event || !GameMemory::IsReadable(m_career, Profile::CareerExtent) || !GameMemory::MatchesCode(
            Profile::RelocateToEvent,
            Profile::NotifySignature
        ))
    {
        return false;
    }
    using Relocate = bool(NFSMOD_THISCALL*)(native::GManager*, std::uint32_t, bool);
    return GameMemory::GetRebasedFunction<Relocate>(Profile::RelocateToEvent)(m_career, event, startPursuit);
}

bool GManager::PrepareFreeRoamFromSafehouse(std::uint32_t event) const
{
    if (!event || !GameMemory::IsReadable(m_career, Profile::CareerExtent))
    {
        return false;
    }
    MW05::GetField<std::uint32_t>(m_career, Profile::LaunchEvent) = event;
    MW05::GetField<std::uint8_t>(m_career, Profile::LaunchFromSafehouse) = 0u;
    MW05::GetField<std::uint32_t>(m_career, Profile::LaunchRace) = 0u;
    return true;
}
} // namespace NFSMODSDK::MW05
