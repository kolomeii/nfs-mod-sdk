#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>

namespace NFSMODSDK::MW05
{
// Borrowed list from the current world. Do not retain it across world loading.
class ActiveVehicleAudioList final
{
public:
    static ActiveVehicleAudioList Get();

    int GetCount() const
    {
        return m_count;
    }

    MW05::ActiveVehicleAudioComponent* GetComponent(int index) const;

private:
    MW05::ActiveVehicleAudioComponent** m_data = nullptr;
    int m_count = 0;
};
} // namespace NFSMODSDK::MW05
