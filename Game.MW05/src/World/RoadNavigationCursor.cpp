#include <NFSMODSDK/Game.MW05/World/RoadNavigationCursor.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/SoundAIAbi.h>

namespace NFSMODSDK::MW05
{
bool RoadNavigationCursor::ReadStreetSpeechId(int& street) const
{
    using Profile = MW05::abi::SoundAI;
    if (!GameMemory::IsReadable(m_object, Profile::NavigationExtent) || !GameMemory::MatchesCode(
            Profile::StreetSpeechId,
            Profile::StreetSpeechIdSignature
        ))
    {
        return false;
    }
    const auto value = GameMemory::GetRebasedFunction<int(NFSMOD_THISCALL *)(native::RoadNavigation*)>(
        Profile::StreetSpeechId
    )(m_object);
    if (value <= 0 || value >= static_cast<int>(Profile::FirstInvalidStreet))
    {
        return false;
    }
    street = value;
    return true;
}
} // namespace NFSMODSDK::MW05
