#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
// Borrowed native registry. Validate both operations before exchanging a voice.
class VoiceRegistry final
{
public:
    static VoiceRegistry Get();
    bool CanExchange() const;
    void Register(int voiceId) const;
    void Unregister(int voiceId) const;

private:
    explicit VoiceRegistry(native::VoiceRegistry* object) :
        m_object(object)
    {
    }

    native::VoiceRegistry* m_object;
};
} // namespace NFSMODSDK::MW05
