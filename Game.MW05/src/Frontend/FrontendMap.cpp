#include <NFSMODSDK/Game.MW05/Frontend/FrontendMap.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <initializer_list>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Career/MilestoneMenuAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::MilestoneMenu;

void MapInterpolator::SetDestination(const float (&position)[2]) const
{
    using Set = void(NFSMOD_THISCALL*)(native::MapInterpolator*, const float*);
    GameMemory::GetRebasedFunction<Set>(Profile::SetMapDestination)(m_object, position);
}

void MapInterpolator::SnapToDestination() const
{
    // Stock map refresh at 5481E3..548245: retain the target velocity.
    for (const auto axis : {std::size_t{0}, Profile::SecondAxis})
    {
        MW05::GetField<float>(m_object, axis) = MW05::GetField<float>(m_object, axis + Profile::AxisTarget);
        MW05::GetField<float>(m_object, axis + Profile::AxisCurrentVelocity) = MW05::GetField<float>(
            m_object,
            axis + Profile::AxisTargetVelocity
        );
        MW05::GetField<std::uint16_t>(m_object, axis + Profile::AxisState) = 0u;
    }
}

bool FrontendMap::IsValid() const
{
    return GameMemory::IsReadable(m_object, Profile::MapState + sizeof(std::uint32_t));
}

void FrontendMap::Setup(native::FrontendMapResource* resource) const
{
    using Setup = void(NFSMOD_THISCALL*)(native::FrontendMap*, unsigned, native::FrontendMapResource*, unsigned, unsigned);
    GameMemory::GetRebasedFunction<Setup>(Profile::SetupMap)(m_object, 0u, resource, 0u, 0u);
    MW05::GetField<std::uint8_t>(m_object, Profile::MapState) = 0u;
}

MapInterpolator FrontendMap::GetZoom() const
{
    return MapInterpolator(
        reinterpret_cast<native::MapInterpolator*>(reinterpret_cast<std::uint8_t*>(m_object) + Profile::MapZoom)
    );
}

MapInterpolator FrontendMap::GetPosition() const
{
    return MapInterpolator(
        reinterpret_cast<native::MapInterpolator*>(reinterpret_cast<std::uint8_t*>(m_object) + Profile::MapPosition)
    );
}

void FrontendMap::Update() const
{
    if (!IsValid())
    {
        return;
    }
    using Update = void(NFSMOD_THISCALL*)(native::FrontendMap*);
    GameMemory::GetRebasedFunction<Update>(Profile::UpdateMap)(m_object);
}
} // namespace NFSMODSDK::MW05
