#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::performance_menu
{
// FEPerformanceStateManager publishes the career and challenge variants of
// TreeMenu_Customize. Slots +94/+98 receive focus/accept, +44 ends dialogs.
inline constexpr std::array<std::uintptr_t, 2> PublishCalls{0x005AAF6C, 0x005AAFA6};
inline constexpr std::uintptr_t ReplaceTreeLevel = 0x0056F6C0;
inline constexpr std::uintptr_t Select = 0x005BE800;
inline constexpr std::uintptr_t Focus = 0x005AAB50;
inline constexpr std::uintptr_t UpdateUpgradeInfo = 0x005A10D0;
// cdecl(method path, output, receiver path, argument count, ...). Both paths start at _level0.
inline constexpr std::uintptr_t InvokeAptMethod = 0x009E7CE0;
inline constexpr std::uintptr_t AptGetLevel = 0x009E6630;
inline constexpr std::uintptr_t AptInternName = 0x0082EC90;
inline constexpr std::uintptr_t AptReleaseName = 0x0082ECB0;
inline constexpr std::uintptr_t AptFindValue = 0x009EB970;
inline constexpr std::uintptr_t AptNewString = 0x0082EDB0;
inline constexpr std::uintptr_t AptWriteString = 0x009DB300;
inline constexpr std::uintptr_t AptSetMember = 0x009EA720;
inline constexpr std::uintptr_t FormatCurrency = 0x00597AD0;
inline constexpr std::uintptr_t EquipmentOwnedStatus = 0x00BF4EEC;
inline constexpr std::uintptr_t EquipmentAvailableStatus = 0x00BF4ED4;
inline constexpr std::uintptr_t EquipmentLockedStatus = 0x00BF4F24;
inline constexpr std::uintptr_t DialogResult = 0x005BEC90;
inline constexpr std::uintptr_t FinishDialog = 0x00587020;
inline constexpr std::uintptr_t ShowDialog = 0x005A3BE0;
inline constexpr std::uintptr_t ConvertAptText = 0x005718D0;
inline constexpr std::uintptr_t LookupDialogLabel = 0x00586630;
inline constexpr std::uintptr_t AddDalInt = 0x00519600;
inline constexpr std::uintptr_t SelectSlot = 0x00BF2244;
inline constexpr std::uintptr_t FocusSlot = 0x00BF2240;
inline constexpr std::uintptr_t DialogResultSlot = 0x00BF21F0;
inline constexpr std::uintptr_t AptInterpreter = 0x0135D520;
inline constexpr std::uintptr_t AptUndefined = 0x0135C388;
inline constexpr std::uintptr_t DialogConfig = 0x00D992D0;
inline constexpr std::uintptr_t DialogScreenInstance = 0x00D992CC;

inline constexpr std::array<unsigned char, 8> ReplaceTreeLevelPrefix = {0x6A,0xFF,0x68,0x38,0xB9,0xB9,0x00,0x64};
inline constexpr std::array<unsigned char, 8> SelectPrefix = {0x6A,0xFF,0x68,0x38,0xF7,0xB9,0x00,0x64};
inline constexpr std::array<unsigned char, 8> FocusPrefix = {0x83,0xEC,0x08,0x55,0x56,0x8B,0xF1,0x8B};
inline constexpr std::array<unsigned char, 8> UpdateUpgradeInfoPrefix = {0x81,0xEC,0x98,0x01,0x00,0x00,0xA1,0x88};
inline constexpr std::array<unsigned char, 14> InvokeAptMethodPrefix = {0x55,0x8B,0xEC,0x51,0x68,0x24,0x1F,0xC9,0x00,0xB9,0xC0,0xD4,0x35,0x01};
inline constexpr std::array<unsigned char, 8> AptGetLevelPrefix = {0x55,0x8B,0xEC,0x83,0xEC,0x10,0x68,0x24};
inline constexpr std::array<unsigned char, 8> AptInternNamePrefix = {0x8B,0x44,0x24,0x04,0x56,0x50,0x8B,0xF1};
inline constexpr std::array<unsigned char, 8> AptReleaseNamePrefix = {0x8B,0x01,0x50,0xE8,0x88,0x2A,0x1B,0x00};
inline constexpr std::array<unsigned char, 8> AptFindValuePrefix = {0x55,0x8B,0xEC,0x83,0xEC,0x54,0x89,0x4D};
inline constexpr std::array<unsigned char, 8> AptNewStringPrefix = {0x68,0xF4,0x9F,0xBD,0x00,0xE8,0x56,0xDA};
inline constexpr std::array<unsigned char, 8> AptWriteStringPrefix = {0x55,0x8B,0xEC,0x83,0xEC,0x08,0x89,0x4D};
inline constexpr std::array<unsigned char, 8> AptSetMemberPrefix = {0x55,0x8B,0xEC,0x83,0xEC,0x34,0x89,0x4D};
inline constexpr std::array<unsigned char, 8> FormatCurrencyPrefix = {0x8B,0x4C,0x24,0x08,0x8B,0x54,0x24,0x04};
inline constexpr std::array<unsigned char, 8> DialogResultPrefix = {0x56,0x8B,0xF1,0x8B,0x46,0x04,0x83,0xC0};
inline constexpr std::array<unsigned char, 8> FinishDialogPrefix = {0x8B,0x44,0x24,0x04,0x89,0x41,0x10,0xC6};
inline constexpr std::array<unsigned char, 8> ShowDialogPrefix = {0x8B,0x0D,0xD0,0x92,0xD9,0x00,0x53,0x56};
inline constexpr std::array<unsigned char, 8> ConvertAptTextPrefix = {0x56,0x57,0x8B,0x7C,0x24,0x10,0x33,0xC9};
inline constexpr std::array<unsigned char, 8> LookupDialogLabelPrefix = {0x8B,0x0D,0x40,0x93,0xD9,0x00,0x85,0xC9};
inline constexpr std::array<unsigned char, 8> AddDalIntPrefix = {0x80,0x79,0x49,0x00,0x74,0x0F,0x8B,0x44};
}
