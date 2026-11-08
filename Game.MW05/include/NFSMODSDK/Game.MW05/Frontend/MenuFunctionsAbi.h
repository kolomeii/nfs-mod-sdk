#pragma once

#include <NFSMODSDK/Core/NativeFunction.h>
#include <NFSMODSDK/Core/CallingConventions.h>
#include <NFSMODSDK/Game.MW05/Forward.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>
#include <NFSMODSDK/Game.MW05/Career/MilestoneMenuAbi.h>
#include <NFSMODSDK/Game.MW05/Frontend/QuickRaceOptionsAbi.h>

namespace NFSMODSDK::MW05::abi::menu_functions
{
// Existing supported-build contracts; callers retain their installation checks.
inline constexpr NativeFunction<void*(NFSMOD_CDECL*)(std::size_t)> AllocateIconOption{
    MW05::address::function::GameAllocate
};
inline constexpr NativeFunction<native::IconOption*(NFSMOD_THISCALL*)(
    native::IconOption*, std::uint32_t, std::uint32_t, std::uint32_t)> ConstructIconOption{
    MW05::address::function::ConstructIconOption
};
inline constexpr NativeFunction<void*(NFSMOD_CDECL*)(std::size_t)> AllocateGridOption{
    MW05::abi::MilestoneMenu::AllocateOption
};
inline constexpr NativeFunction<native::GridMenuOption*(NFSMOD_THISCALL*)(
    native::GridMenuOption*, std::uint32_t, std::uint32_t)> ConstructGridOption{
    MW05::abi::MilestoneMenu::ConstructOption
};
inline constexpr NativeFunction<void*(NFSMOD_CDECL*)(std::size_t)> AllocateQuickRaceToggle{
    quick_race_options::Allocate
};
inline constexpr NativeFunction<void*(NFSMOD_THISCALL*)(void*, bool)> ConstructQuickRaceToggle{
    quick_race_options::ConstructToggle
};
inline constexpr NativeFunction<int(NFSMOD_THISCALL*)(void*, void*, int)> AddQuickRaceToggle{
    quick_race_options::AddToggle
};
inline constexpr NativeFunction<void*(NFSMOD_CDECL*)(std::size_t)> AllocateCarSelectNode{
    MW05::address::function::AllocateCarSelectNode
};
// Varargs and the fixed argument lists match the native dialog wrappers.
inline constexpr NativeFunction<std::uint32_t(NFSMOD_CDECL*)(
    const char*, const char*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, const char*, ...)> CreateOkDialog{
    MW05::address::function::CreateDirectGenericDialog
};
inline constexpr NativeFunction<std::uint32_t(NFSMOD_CDECL*)(
    const char*, const char*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    const char*, ...)> CreateYesNoDialog{
    MW05::address::function::CreateYesNoDialog
};
} // namespace NFSMODSDK::MW05::abi::menu_functions
