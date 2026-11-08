#include <NFSMODSDK/Game.MW05/Frontend/GridMenu.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Career/MilestoneMenuAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::MilestoneMenu;
// Call only from a validated live screen callback after the menu installer
// verifies the native entrypoints. A transition invalidates all these views.
GridMenuOption GridMenu::GetOption(unsigned index) const
{
    using Get = native::GridMenuOption*(NFSMOD_THISCALL*)(native::GridMenu*, int);
    return GridMenuOption(GameMemory::GetRebasedFunction<Get>(Profile::GridOption)(m_object, static_cast<int>(index)));
}

void GridMenu::Clear() const
{
    using ClearGrid = void(NFSMOD_THISCALL*)(native::GridMenu*);
    GameMemory::GetRebasedFunction<ClearGrid>(Profile::ClearGrid)(m_object);
}

void GridMenu::Refresh() const
{
    using RefreshGrid = void(NFSMOD_THISCALL*)(native::GridMenu*);
    GameMemory::GetRebasedFunction<RefreshGrid>(Profile::RefreshGrid)(m_object);
}

void GridMenu::AddOption(GridMenuOption option) const
{
    using Add = void(NFSMOD_THISCALL*)(native::GridMenu*, native::GridMenuOption*);
    if (option.GetNativeObject())
    {
        GameMemory::GetRebasedFunction<Add>(Profile::AddOption)(m_object, option.GetNativeObject());
    }
}

void GridMenu::Select(int index) const
{
    using SelectOption = void(NFSMOD_THISCALL*)(native::GridMenu*, int);
    GameMemory::GetRebasedFunction<SelectOption>(Profile::SelectOption)(m_object, index);
}
} // namespace NFSMODSDK::MW05
