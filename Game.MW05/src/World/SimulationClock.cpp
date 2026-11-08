#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>

#include <NFSMODSDK/Core/GameMemory.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>

namespace NFSMODSDK::MW05
{
SimulationClock* SimulationClock::Get()
{
    auto** slot = reinterpret_cast<SimulationClock**>(GameMemory::Rebase(address::global::SimulationClock));
    if (!GameMemory::IsReadable(slot) || !*slot || !GameMemory::IsReadable(*slot, MinimumReadableSize))
    {
        return nullptr;
    }
    return *slot;
}
} // namespace NFSMODSDK::MW05
