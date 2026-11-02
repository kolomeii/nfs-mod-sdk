#include <NFSMODSDK/Game.MW05/Frontend/FrontendScreen.h>
#include <NFSMODSDK/Game.MW05/Career/CareerScreens.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Career/MilestoneMenuAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::MilestoneMenu;

bool BountyOption::IsValid() const
{
    return GameMemory::IsReadable(m_object, Profile::OptionExtent);
}

bool BountyOption::IsLocked() const
{
    return !IsValid() || MW05::GetField<std::uint8_t>(m_object, Profile::OptionLocked);
}

unsigned BountyOption::GetEventIndex() const
{
    return MW05::GetField<unsigned>(m_object, Profile::OptionEventIndex);
}

BountyOption BountyScreen::GetSelectedOption() const
{
    return BountyOption(MW05::GetField<native::BountyOption*>(m_object, Profile::Selected));
}

const char* BountyScreen::GetPackageName() const
{
    return FrontendScreen(reinterpret_cast<native::FrontendScreen*>(m_object)).GetPackageName();
}

void ReputationOverview::SetChallengeEligibility(bool eligible) const
{
    MW05::GetField<std::uint8_t>(m_object, Profile::OverviewEligible) = eligible ? 1u : 0u;
    MW05::GetField<std::uint8_t>(m_object, Profile::OverviewPending) = 0u;
}

const char* ReputationOverview::GetPackageName() const
{
    return FrontendScreen(reinterpret_cast<native::FrontendScreen*>(m_object)).GetPackageName();
}
} // namespace NFSMODSDK::MW05
