#include <NFSMODSDK/Game.MW05/Audio/MusicContext.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
bool MusicContext::ReadPursuitReferences(int& count) const
{
    if (!GameMemory::IsReadable(m_object, MW05::layout::AudioManagerPursuitScoreReferences + sizeof(int)))
    {
        return false;
    }
    count = MW05::GetField<int>(m_object, MW05::layout::AudioManagerPursuitScoreReferences);
    return true;
}

bool MusicContext::SetPursuitReferences(int count) const
{
    int previous = 0;
    if (!ReadPursuitReferences(previous))
    {
        return false;
    }
    MW05::GetField<int>(m_object, MW05::layout::AudioManagerPursuitScoreReferences) = count;
    return true;
}
} // namespace NFSMODSDK::MW05
