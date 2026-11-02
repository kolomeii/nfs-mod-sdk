#include <NFSMODSDK/Game.MW05/World/Activity.h>

#include <cstring>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/World/ActivityAbi.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>

namespace NFSMODSDK::MW05
{
namespace
{
template <std::size_t Size>
bool Matches(std::uintptr_t address, const std::uint8_t (&signature)[Size])
{
    const auto* code = reinterpret_cast<const void*>(address);
    return GameMemory::IsExecutableAddress(code) && GameMemory::IsReadable(code, Size) && std::memcmp(
               code,
               signature,
               Size
           ) == 0;
}

native::GActivity* Resolve(std::uint32_t key)
{
    const auto address = GameMemory::Rebase(MW05::address::function::ResolveGameplayActivity);
    auto** manager = reinterpret_cast<void**>(GameMemory::Rebase(MW05::address::global::CareerManager));
    if (!key || !GameMemory::IsReadable(manager) || !*manager || !Matches(address, MW05::activity::ResolveSignature))
    {
        return nullptr;
    }
    auto* activity = reinterpret_cast<MW05::activity::Resolve>(address)(&key);
    return GameMemory::IsReadable(activity, MW05::activity::MinimumReadableSize) ? activity : nullptr;
}
} // namespace

GActivity::GActivity(std::uint32_t activityKey) :
    m_activityKey(activityKey)
{
}

std::uint32_t GActivity::GetKey() const
{
    return m_activityKey;
}

bool GActivity::IsValid() const
{
    return Resolve(m_activityKey) != nullptr;
}

bool GActivity::NotifyRacePlacement(native::ISimable* racer, int placement) const
{
    const auto address = GameMemory::Rebase(MW05::address::function::NotifyRacePlacement);
    if (placement < 1 || !GameMemory::IsReadable(racer, 12u) || !Matches(
            address,
            MW05::activity::NotifyRacePlacementSignature
        ))
    {
        return false;
    }
    auto* activity = Resolve(m_activityKey);
    if (!activity)
    {
        return false;
    }
    // 60AA00 -> 6044C0 -> 654AF0: 28-byte message, payload at +10/+14/+18.
    reinterpret_cast<MW05::activity::NotifyRacePlacement>(address)(activity, racer, placement);
    return true;
}

bool GActivity::NotifyFinished() const
{
    const auto address = GameMemory::Rebase(MW05::address::function::NotifyActivityFinished);
    if (!Matches(address, MW05::activity::NotifyFinishedSignature))
    {
        return false;
    }
    auto* activity = Resolve(m_activityKey);
    if (!activity)
    {
        return false;
    }
    // 605420 -> 604820 -> 654AF0: 20-byte message, activity handle at +10.
    reinterpret_cast<MW05::activity::NotifyFinished>(address)(activity);
    return true;
}
} // namespace NFSMODSDK::MW05
