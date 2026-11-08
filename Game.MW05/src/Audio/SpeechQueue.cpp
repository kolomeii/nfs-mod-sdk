#include <NFSMODSDK/Game.MW05/Audio/SpeechQueue.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Audio/SoundAIAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::SoundAI;

SpeechEvent SpeechEvent::GetPending()
{
    auto** slot = reinterpret_cast<void**>(GameMemory::Rebase(Profile::PendingEvent));
    return SpeechEvent(reinterpret_cast<native::SpeechEvent*>(GameMemory::IsReadable(slot) ? *slot : nullptr));
}

SpeechEvent SpeechEvent::GetPlaying()
{
    auto** slot = reinterpret_cast<void**>(GameMemory::Rebase(Profile::SpeechRuntime));
    return SpeechEvent(
        reinterpret_cast<native::SpeechEvent*>(GameMemory::IsReadable(slot) && GameMemory::IsReadable(
                                                   *slot,
                                                   Profile::RuntimeExtent
                                               )
                                                   ? MW05::GetField<void*>(*slot, Profile::RuntimePlayingEvent)
                                                   : nullptr)
    );
}

bool SpeechEvent::Matches(native::EAXCop* actor, std::uintptr_t descriptor) const
{
    // 713CEE: descriptor at +0; 713CFA: actor at +0C.
    return GameMemory::IsReadable(m_object, Profile::SpeechEventExtent) && MW05::GetField<void
               *>(m_object, Profile::SpeechEventActor) == actor && (!descriptor || MW05::GetField<std::uintptr_t>(
                                                                        m_object,
                                                                        Profile::EventDescriptor
                                                                    ) == GameMemory::Rebase(descriptor));
}

SpeechSearchResult SpeechQueue::FindQueued(native::EAXCop* actor, std::uintptr_t descriptor)
{
    for (std::uintptr_t offset = 0; offset < Profile::SpeechQueuesExtent; offset += Profile::SpeechQueueStride)
    {
        const SpeechQueue queue(
            reinterpret_cast<native::SpeechQueue*>(GameMemory::Rebase(Profile::SpeechQueues + offset))
        );
        const auto result = queue.Find(actor, descriptor);
        if (result != SpeechSearchResult::Absent)
        {
            return result;
        }
    }
    return SpeechSearchResult::Absent;
}

bool SpeechQueue::CanClearPoliceQueues()
{
    return GameMemory::MatchesCode(
        MW05::address::function::ClearPoliceSpeechQueue,
        MW05::profile::kExpectedClearPoliceSpeechQueue
    );
}

void SpeechQueue::ClearPoliceQueues()
{
    GameMemory::GetRebasedFunction<void(NFSMOD_CDECL*)()>(MW05::address::function::ClearPoliceSpeechQueue)();
}

SpeechSearchResult SpeechQueue::Find(native::EAXCop* actor, std::uintptr_t descriptor) const
{
    if (!GameMemory::IsReadable(m_object, 8))
    {
        return SpeechSearchResult::Unreadable;
    }
    auto* first = MW05::GetField<void**>(m_object, Profile::QueueBegin);
    auto* last = MW05::GetField<void**>(m_object, Profile::QueueEnd);
    const auto bytes = reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first);
    if (!bytes)
    {
        return SpeechSearchResult::Absent;
    }
    if (bytes > 4096u || bytes % sizeof(void*) || !GameMemory::IsReadable(first, bytes))
    {
        return SpeechSearchResult::Unreadable;
    }
    for (auto* item = first; item != last; ++item)
    {
        if (SpeechEvent(reinterpret_cast<native::SpeechEvent*>(*item)).Matches(actor, descriptor))
        {
            return SpeechSearchResult::Found;
        }
    }
    return SpeechSearchResult::Absent;
}
} // namespace NFSMODSDK::MW05
