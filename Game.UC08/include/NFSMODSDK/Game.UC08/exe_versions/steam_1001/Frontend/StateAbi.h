#pragma once
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::state
{
// FEManager::FindScreen (551DC0) and the top screen accessor (551E00).
struct Screen { unsigned id, reserved; void* instance; };
struct Stack { unsigned reserved; Screen screens[25]; int top; };
static_assert(sizeof(Screen) == 12 && sizeof(Stack) == 0x134);
inline constexpr unsigned Pause = 0x27, Customize = 0x28;
// 5613F4 compares the item ID, 56141E stores its zero-based row.
inline constexpr unsigned FocusIndex = 0x14;
// 560BB6/560C73 publish and clear the screen. 54EB8D..54EC52 exports
// the corresponding title, body, count and button strings to APT.
inline constexpr std::uintptr_t DialogScreen = 0x00D992CC;
inline constexpr std::uintptr_t DialogConfig = 0x00D992D0;
inline constexpr std::uintptr_t DialogTable = 0x00BE9F94;
struct Dialog
{
    std::uintptr_t table;
    unsigned flags, reserved;
    unsigned char count, padding[3];
    const unsigned char* title;
    const unsigned char* body;
    const unsigned char* buttons[3];
};
static_assert(sizeof(Dialog) == 0x24);
// 57B6A2..57B6CC iterates active police IVehicles, including air units.
inline constexpr std::uintptr_t PoliceVehicles = 0x00DE956C;
inline constexpr std::uintptr_t PoliceCount = 0x00DE9574;
}
