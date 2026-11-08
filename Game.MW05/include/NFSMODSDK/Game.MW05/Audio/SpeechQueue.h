#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed events/queue; native code owns and may remove their entries.
class SpeechEvent final
{
public:
    explicit SpeechEvent(native::SpeechEvent* object) :
        m_object(object)
    {
    }

    static SpeechEvent GetPending();
    static SpeechEvent GetPlaying();
    bool Matches(native::EAXCop* actor, std::uintptr_t descriptor) const;

private:
    native::SpeechEvent* m_object;
};

enum class SpeechSearchResult
{
    Absent, Found, Unreadable
};

class SpeechQueue final
{
public:
    explicit SpeechQueue(native::SpeechQueue* object) :
        m_object(object)
    {
    }

    static SpeechSearchResult FindQueued(native::EAXCop* actor, std::uintptr_t descriptor);
    static bool CanClearPoliceQueues();
    // Requires CanClearPoliceQueues() before starting the reset transaction.
    static void ClearPoliceQueues();
    SpeechSearchResult Find(native::EAXCop* actor, std::uintptr_t descriptor) const;

private:
    native::SpeechQueue* m_object;
};
} // namespace NFSMODSDK::MW05
