#include <NFSMODSDK/Game.MW05/Audio/AudioManager.h>

#include <cmath>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>
#include <NFSMODSDK/Game.MW05/Constants.h>
#include <NFSMODSDK/Game.MW05/Layouts.h>

namespace NFSMODSDK::MW05
{
AudioManager* AudioManager::Get()
{
    auto** slot = reinterpret_cast<AudioManager**>(GameMemory::Rebase(MW05::address::global::AudioManager));
    if (!GameMemory::IsReadable(slot) || !GameMemory::IsReadable(*slot, MW05::layout::AudioManagerSettingsExtent))
    {
        return nullptr;
    }
    return *slot;
}

bool AudioManager::IsMenuPaused()
{
    const auto* flags = reinterpret_cast<const std::uint32_t*>(GameMemory::Rebase(
        MW05::address::global::SoundControlFlags
    ));
    return GameMemory::IsReadable(flags, sizeof(*flags)) && (*flags & MW05::sound_control_flag::PauseMenu) != 0;
}

bool AudioManager::ReadCarVolume(float& volume) const
{
    // AOCarVol::OnChange (0x50F320) publishes the profile audio block through
    // 0x4AECB0. AudioManager +0x24 points to it; car volume is at block +0x18.
    volume = 0.0f;
    if (!GameMemory::IsReadable(this, MW05::layout::AudioManagerSettingsExtent))
    {
        return false;
    }
    const auto* settings = MW05::GetField<void*>(this, MW05::layout::AudioManagerSettings);
    if (!GameMemory::IsReadable(settings, MW05::layout::AudioSettingsCarVolumeExtent))
    {
        return false;
    }
    const float value = MW05::GetField<float>(settings, MW05::layout::AudioSettingsCarVolume);
    if (!std::isfinite(value))
    {
        return false;
    }
    volume = value;
    return true;
}

MW05::MusicContext AudioManager::GetMusicContext() const
{
    return MW05::MusicContext(
        GameMemory::IsReadable(this, MW05::layout::AudioManagerMusicContext + sizeof(void*))
            ? MW05::GetField<native::MusicContext*>(this, MW05::layout::AudioManagerMusicContext)
            : nullptr
    );
}
} // namespace NFSMODSDK::MW05
