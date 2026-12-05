#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::recovery
{
namespace address
{
inline constexpr std::uintptr_t GenericMessageKey = 0x004038E0;
inline constexpr std::uintptr_t GenericMessageVtable = 0x00BF9CD4;
inline constexpr std::uintptr_t ShowMessage = 0x005CCF40;
inline constexpr std::uintptr_t ShowMessageSlot = 0x00BF9CD8;
inline constexpr std::uintptr_t HideMessage = 0x005C8730;
inline constexpr std::uintptr_t RequestPause = 0x005C9FB0;
inline constexpr std::uintptr_t PauseFrame = 0x00598070;
inline constexpr std::uintptr_t PauseFrameSlot = 0x00BF0178;
inline constexpr std::uintptr_t DispatchSelection = 0x005639A0;
inline constexpr std::uintptr_t CurrentPause = 0x00DAD104;
inline constexpr std::uintptr_t PendingChild = 0x00DAD100;
} // namespace address
namespace layout
{
inline constexpr std::size_t ControllerState = 0x04;
inline constexpr std::size_t TransitionState = 0x18;
inline constexpr std::size_t PendingScreen = 0x20;
inline constexpr std::size_t DeferredState = 0x24;
inline constexpr std::size_t PendingTransitions = 0x28;
inline constexpr std::size_t ChildController = 0x34;
inline constexpr unsigned ReadyState = 0;
inline constexpr std::size_t HUDOwner = 0x04;
inline constexpr std::size_t TopEntries = 0x58; // Relative to IGenericMessage, not primary GenericMessage.
inline constexpr std::size_t EntrySize = 0x22C;
inline constexpr unsigned TopEntryCount = 3;
inline constexpr std::size_t EntryState = 0x220;
inline constexpr unsigned VisibleState = 3;
} // namespace layout
inline constexpr unsigned TopGroup = 1;
inline constexpr int CriticalPriority = 4; // Stock group-one critical notification policy.
inline constexpr unsigned TextStyle = 1;
inline constexpr unsigned TextAnimation = 0xA6797F23;
inline constexpr unsigned PersistentKind = 2;
inline constexpr std::array<vehicle::EntrySignature, 6> EntrySignatures = {{
    {address::GenericMessageKey, {0xB8, 0x30, 0xAB, 0xBD, 0x00, 0xC3, 0xCC, 0xCC}, 8},
    {address::ShowMessage, {0x53, 0x8B, 0x5C, 0x24, 0x18, 0x55, 0x56, 0x57}, 8},
    {address::HideMessage, {0x53, 0x55, 0x56, 0x57, 0x33, 0xED, 0x8B, 0xD9}, 8},
    {address::RequestPause, {0x6A, 0xFF, 0x68, 0x2F, 0x31, 0xBA, 0x00, 0x64}, 8},
    {address::PauseFrame, {0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x04, 0x06, 0x57}, 8},
    {address::DispatchSelection, {0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x34, 0x85, 0xC0}, 8},
}};
} // namespace NFSMODSDK::UC08::recovery
