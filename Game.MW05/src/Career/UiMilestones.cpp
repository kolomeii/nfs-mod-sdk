#include <NFSMODSDK/Game.MW05/Frontend/FrontendScreen.h>
#include <NFSMODSDK/Game.MW05/Career/UiMilestones.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Career/MilestoneMenuAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::MilestoneMenu;

UIMilestones UIMilestones::CreateFromGrid(native::GridMenu* grid)
{
    return UIMilestones(
        reinterpret_cast<native::UIMilestones*>(reinterpret_cast<std::uint8_t*>(grid) - Profile::GridOffset)
    );
}

const char* UIMilestones::GetPackageName() const
{
    return FrontendScreen(reinterpret_cast<native::FrontendScreen*>(m_object)).GetPackageName();
}

GridMenu UIMilestones::GetGrid() const
{
    return GridMenu(
        reinterpret_cast<native::GridMenu*>(reinterpret_cast<std::uint8_t*>(m_object) + Profile::GridOffset)
    );
}

FrontendMap UIMilestones::GetMap() const
{
    return FrontendMap(MW05::GetField<native::FrontendMap*>(m_object, Profile::Map));
}

native::FrontendMapResource* UIMilestones::GetMapResource() const
{
    return MW05::GetField<native::FrontendMapResource*>(m_object, Profile::MapResource);
}

unsigned UIMilestones::GetSelectedIndex(unsigned count) const
{
    const auto selected = MW05::GetField<native::GridMenuOption*>(m_object, Profile::Selected);
    for (unsigned i = 0; i < count; ++i)
    {
        if (selected && GetGrid().GetOption(i).GetNativeObject() == selected)
        {
            return i;
        }
    }
    return count;
}

void UIMilestones::SetTitleObject(std::uint32_t hash) const
{
    MW05::GetField<std::uint32_t>(m_object, Profile::TitleObject) = hash;
}

void UIMilestones::NotifyGrid(std::uint32_t message, void* object, std::uint32_t param1, std::uint32_t param2) const
{
    using Notify = void(NFSMOD_THISCALL*)(void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
    GameMemory::GetRebasedFunction<Notify>(Profile::BaseNotify)(m_object, message, object, param1, param2);
}
} // namespace NFSMODSDK::MW05
