#pragma once

#include "InputAbi.h"

#include <array>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::input
{
// Static hooks: each relative CALL must still target its stock routine before publication.
// ResetQueue must preserve EDX across the shim; no device layout is asserted here.
// UnregisterQueue loads the count and list at entry.
inline constexpr std::uintptr_t QueueList = 0x00D3BA74;
inline constexpr std::uintptr_t QueueCount = 0x00D3BA7C;
// Allocation receiver in the Steam ActionQueue mapping path.
inline constexpr std::uintptr_t MemoryPool = 0x00DA5320;
// FEControllerOptionsScreenPC destructor compares and clears this pointer.
inline constexpr std::uintptr_t OptionsSingleton = 0x00D994C0;
inline constexpr std::uintptr_t FindLanguageString = 0x005510B0;
inline constexpr std::uintptr_t InitializeDeviceSlot = 0x00C0D3E8;
inline constexpr std::uintptr_t DestroyOptionsSlot = 0x00BEACDC;
struct HookSite { std::uintptr_t address; std::uintptr_t original; };

inline constexpr std::array<HookSite, 2> UpdateQueueCalls = {{
    {0x0069D47F, UpdateQueues},
    {0x0069D546, UpdateQueues},
}};
inline constexpr std::array<HookSite, 4> EnqueueCalls = {{
    {0x0069A3C4, Enqueue},
    {0x0069C4FD, Enqueue},
    {0x0069C56F, Enqueue},
    {0x0069CD41, Enqueue},
}};
inline constexpr std::array<HookSite, 11> ResetQueueCalls = {{
    {0x00434223, ResetQueue},
    {0x00592D48, ResetQueue},
    {0x005D5142, ResetQueue},
    {0x0069A20C, ResetQueue},
    {0x0069A22E, ResetQueue},
    {0x0069A2D1, ResetQueue},
    {0x0069A2EF, ResetQueue},
    {0x0069A30D, ResetQueue},
    {0x0083193D, ResetQueue},
    {0x0083197E, ResetQueue},
    {0x00833ED7, ResetQueue},
}};
inline constexpr HookSite UnregisterQueueHook{UnregisterQueueCall, UnregisterQueue};
inline constexpr HookSite UpdateMappingsCall{0x0069D28A, UpdateMappings};
inline constexpr std::array<HookSite, 4> ControlCountCalls = {{
    {0x0055609E, GetControlCount},
    {0x005669F5, GetControlCount},
    {0x00566BAE, GetControlCount},
    {0x0058BCE1, GetControlCount},
}};
inline constexpr std::array<HookSite, 6> BindingCalls = {{
    {0x005560D3, GetBinding},
    {0x005560FA, GetBinding},
    {0x00566A3C, GetBinding},
    {0x00566ADE, GetBinding},
    {0x00566BE3, GetBinding},
    {0x00566C0A, GetBinding},
}};
inline constexpr std::array<HookSite, 2> KeyNameCalls = {{
    {0x0058BD19, GetKeyName},
    {0x0058BD37, GetKeyName},
}};
inline constexpr HookSite ControlLabelCall{0x0058BD6E, GetControlLabel};
inline constexpr HookSite LabelLanguageCall{0x0058BE24, FindLanguageString};
inline constexpr HookSite ClearBindingCall{0x00556322, ClearBinding};
inline constexpr HookSite KeyboardDefaultsCall{0x005669B0, KeyboardDefaults};
inline constexpr std::array<HookSite, 16> AssignBindingCalls = {{
    {0x00682381, AssignBinding},
    {0x006823B2, AssignBinding},
    {0x00682413, AssignBinding},
    {0x0068245A, AssignBinding},
    {0x006824A5, AssignBinding},
    {0x006824EC, AssignBinding},
    {0x00682536, AssignBinding},
    {0x00682584, AssignBinding},
    {0x006825DF, AssignBinding},
    {0x00682624, AssignBinding},
    {0x00682672, AssignBinding},
    {0x006826BA, AssignBinding},
    {0x00682707, AssignBinding},
    {0x00682752, AssignBinding},
    {0x0068279E, AssignBinding},
    {0x00682850, AssignBinding},
}};
inline constexpr std::array<HookSite, 2> StoreSettingsCalls = {{
    {0x00598AF8, StoreSettings},
    {0x00598B1A, StoreSettings},
}};
inline constexpr HookSite EnqueueActionNameCall{0x0069A2C1, ActionName};
// The Steam controller-options handler contains a CALL in place of the old JMP route.
inline constexpr HookSite BeginRebindHook{BeginRebindCall, BeginRebind};
// Immediate ECX operand in UpdateDevice, just before the DeviceSuppressed call.
inline constexpr std::uintptr_t DeviceSuppressionOwner = 0x00DF1DE0;
inline constexpr std::uintptr_t DeviceSuppressionOwnerOperand = 0x0069AAD7;
}
