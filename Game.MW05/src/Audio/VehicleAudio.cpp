#include <NFSMODSDK/Game.MW05/Audio/VehicleAudio.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>

namespace NFSMODSDK::MW05
{
ActiveVehicleAudioList ActiveVehicleAudioList::Get()
{
    ActiveVehicleAudioList result;
    auto* listSlot = reinterpret_cast<MW05::ActiveVehicleAudioComponent***>(GameMemory::Rebase(
        MW05::address::global::ActiveVehicleAudioComponents
    ));
    auto* countSlot = reinterpret_cast<const int*>(GameMemory::Rebase(
        MW05::address::global::ActiveVehicleAudioComponentCount
    ));
    if (!GameMemory::IsReadable(listSlot) || !GameMemory::IsReadable(countSlot))
    {
        return result;
    }
    constexpr int maximumComponents = 128;
    const int count = *countSlot;
    auto** data = *listSlot;
    if (!data || count <= 0 || count > maximumComponents || !GameMemory::IsReadable(
            data,
            static_cast<std::size_t>(count) * sizeof(*data)
        ))
    {
        return result;
    }
    result.m_data = data;
    result.m_count = count;
    return result;
}

MW05::ActiveVehicleAudioComponent* ActiveVehicleAudioList::GetComponent(int index) const
{
    if (index < 0 || index >= m_count)
    {
        return nullptr;
    }
    auto* component = m_data[index];
    return GameMemory::IsReadable(component, MW05::ActiveVehicleAudioComponent::MinimumReadableSize)
               ? component
               : nullptr;
}
} // namespace NFSMODSDK::MW05
