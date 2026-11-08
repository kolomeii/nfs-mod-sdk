#include <NFSMODSDK/Game.MW05/Audio/VoiceRegistry.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Audio/SoundAIAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::SoundAI;

VoiceRegistry VoiceRegistry::Get()
{
    return VoiceRegistry(
        reinterpret_cast<native::VoiceRegistry*>(reinterpret_cast<void*>(GameMemory::Rebase(Profile::VoiceRegistry)))
    );
}

bool VoiceRegistry::CanExchange() const
{
    return GameMemory::IsReadable(m_object, 8) && MW05::GetField<void*>(m_object, Profile::VoiceRegistryEntries) &&
           GameMemory::MatchesCode(Profile::RegisterVoice, Profile::RegisterVoiceSignature) && GameMemory::MatchesCode(
               Profile::UnregisterVoice,
               Profile::UnregisterVoiceSignature
           );
}

void VoiceRegistry::Register(int id) const
{
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*, int)>(Profile::RegisterVoice)(m_object, id);
}

void VoiceRegistry::Unregister(int id) const
{
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*, int)>(Profile::UnregisterVoice)(m_object, id);
}
} // namespace NFSMODSDK::MW05
