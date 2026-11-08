#include <NFSMODSDK/Game.MW05/Career/SmsContext.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
namespace
{
using QueueFn = void(NFSMOD_THISCALL*)(native::SmsContext*, unsigned);
}

SmsContext SmsContext::Get()
{
    auto** slot = reinterpret_cast<native::SmsContext**>(GameMemory::Rebase(MW05::address::global::SmsContext));
    return SmsContext(GameMemory::IsReadable(slot) ? *slot : nullptr);
}

bool SmsContext::CanQueue() const
{
    const auto queue = GameMemory::GetRebasedFunction<QueueFn>(MW05::address::function::QueueSmsMessage);
    return m_object && GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(queue));
}

bool SmsContext::Queue(unsigned id) const
{
    if (!CanQueue())
    {
        return false;
    }
    // Native context owns queued delivery and duplicate suppression.
    GameMemory::GetRebasedFunction<QueueFn>(MW05::address::function::QueueSmsMessage)(m_object, id);
    return true;
}
} // namespace NFSMODSDK::MW05
