#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::performance_menu
{
inline constexpr unsigned Screen = 0x28; // TreeMenu_Customize factory registry.
inline constexpr unsigned UpgradePackagesLabel = 0x9E2B51E3; // CUST_UPGRADE_PACKAGES; item IDs differ between trees.
inline constexpr unsigned UpgradeInfoScreen = 0x3F;
inline constexpr unsigned DialogOkLabel = 0x417B2601; // COMMON_OK
inline constexpr unsigned CareerCash = 0x1776;
inline constexpr unsigned CurrencyFormatLabel = 0x1AC20237;
inline constexpr std::size_t AptScreenClipName = 0x60;

namespace address
{
inline constexpr std::array<std::uintptr_t, 2> PublishCalls{0x005AAE19, 0x005AAE53};
// FEMainMenu: copies rows into an existing level without pushing history; list, depth, flag.
inline constexpr std::uintptr_t ReplaceTreeLevel = 0x0056F420;
inline constexpr std::uintptr_t SelectSlot = 0x00BF3264; // FEPerformanceStateManager primary +0x98.
inline constexpr std::uintptr_t Select = 0x005BE820; // First argument is item ID; ret 0xC.
inline constexpr std::uintptr_t FocusSlot = 0x00BF3260;
inline constexpr std::uintptr_t Focus = 0x005AAA00; // Item ID, then native movement argument; ret 8.
inline constexpr std::uintptr_t UpdateUpgradeInfo = 0x005A0FC0; // this + price + description, ret 8.
// 55AB80 obtains the Apt screen clip name at +60 before constructing _level0.<name>.Screen.
// The scope resolver (9E7E20) uses FindAptValue for the same _level0 screen path.
inline constexpr std::uintptr_t AptInterpreter = 0x01371320;
inline constexpr std::uintptr_t AptUndefined = 0x01370188;
inline constexpr std::uintptr_t AptGetLevel = 0x009E68A0;
inline constexpr std::uintptr_t AptInternName = 0x0082EA80;
inline constexpr std::uintptr_t AptReleaseName = 0x0082EAA0;
inline constexpr std::uintptr_t AptFindValue = 0x009EBBE0;
inline constexpr std::uintptr_t AptNewString = 0x0082EBA0;
inline constexpr std::uintptr_t AptWriteString = 0x009DB570;
inline constexpr std::uintptr_t AptSetMember = 0x009EA990;
inline constexpr std::uintptr_t FormatCurrency = 0x005979D0;
inline constexpr std::uintptr_t EquipmentInstalledStatus = 0x00BF5F20;
inline constexpr std::uintptr_t EquipmentOwnedStatus = 0x00BF5F0C;
inline constexpr std::uintptr_t EquipmentAvailableStatus = 0x00BF5EF4;
inline constexpr std::uintptr_t EquipmentLockedStatus = 0x00BF5F44;
inline constexpr std::uintptr_t UpgradeInfoContext = 0x00DAD380;
// Native dialog constructs its own copies of body/button strings before opening.
inline constexpr std::uintptr_t DialogResultSlot = 0x00BF3210;
inline constexpr std::uintptr_t DialogResult = 0x005BECB0; // FEPerformanceStateManager primary +0x44.
inline constexpr std::uintptr_t DialogConfig = 0x00DAD050;
inline constexpr std::uintptr_t FinishDialog = 0x00586E70; // this, next state, resume (ret 8).
inline constexpr std::uintptr_t ShowDialog = 0x005A3A90;
inline constexpr std::uintptr_t DialogScreenInstance = 0x00DAD04C;
// Dialog text and buttons both run this byte-to-APT conversion before AptString creation.
inline constexpr std::uintptr_t ConvertAptText = 0x00571630;
inline constexpr std::uintptr_t LookupDialogLabel = 0x005864A0;
inline constexpr std::uintptr_t AddDalInt = 0x00519890;
}

inline constexpr std::array<unsigned char, 6> AptGetLevelPrefix{0x55, 0x8B, 0xEC, 0x83, 0xEC, 0x10};
inline constexpr std::array<unsigned char, 5> AptInternNamePrefix{0x8B, 0x44, 0x24, 0x04, 0x56};
inline constexpr std::array<unsigned char, 5> AptReleaseNamePrefix{0x8B, 0x01, 0x50, 0xE8, 0x08};
inline constexpr std::array<unsigned char, 6> AptFindValuePrefix{0x55, 0x8B, 0xEC, 0x83, 0xEC, 0x54};
inline constexpr std::array<unsigned char, 5> AptNewStringPrefix{0x68, 0xF4, 0xAF, 0xBD, 0x00};
inline constexpr std::array<unsigned char, 6> AptWriteStringPrefix{0x55, 0x8B, 0xEC, 0x83, 0xEC, 0x08};
inline constexpr std::array<unsigned char, 6> AptSetMemberPrefix{0x55, 0x8B, 0xEC, 0x83, 0xEC, 0x34};
inline constexpr std::array<unsigned char, 7> ReplaceTreeLevelPrefix{0x6A, 0xFF, 0x68, 0x38, 0xBB, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> SelectPrefix{0x6A, 0xFF, 0x68, 0xE8, 0xF8, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 5> FocusPrefix{0x83, 0xEC, 0x08, 0x55, 0x56};
inline constexpr std::array<unsigned char, 6> UpgradeInfoPrefix{0xFF, 0x25, 0x54, 0x99, 0xD9, 0x01};
inline constexpr std::array<unsigned char, 7> DialogResultPrefix{0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x04, 0x83};
inline constexpr std::array<unsigned char, 7> FinishDialogPrefix{0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x10};
inline constexpr std::array<unsigned char, 6> ConvertAptTextPrefix{0xFF, 0x25, 0x00, 0xD0, 0xD9, 0x01};
inline constexpr std::array<unsigned char, 6> ShowDialogPrefix{0xFF, 0x25, 0x90, 0x94, 0xD9, 0x01};
inline constexpr std::array<unsigned char, 6> AddDalIntPrefix{0x80, 0x79, 0x49, 0x00, 0x74, 0x0F};
}
