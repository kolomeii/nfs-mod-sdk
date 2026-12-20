#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit_meters
{
// ECX = AIPursuit + Meters. The service holds AIPursuit + ServiceInterface
// in ESI. The callee pops 15 stack words, including five bool* outputs.
inline constexpr std::uintptr_t Update = 0x00431F10;
inline constexpr std::uintptr_t UpdateCall = 0x004540E1;
inline constexpr std::array<unsigned char, 9> UpdatePrefix = {0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0xC8, 0x6D, 0xDE, 0x00};
inline constexpr std::array<unsigned char, 5> UpdateCallCode = {0xE8, 0x2A, 0xDE, 0xFD, 0xFF};
inline constexpr std::uintptr_t UpdateEarlyReturn = 0x00431F7E;
inline constexpr std::uintptr_t UpdateReturn = 0x004320B3;
inline constexpr std::size_t ServiceInterface = 0x04;
inline constexpr std::uintptr_t ServiceVtable = 0x00BDE560;
inline constexpr std::uintptr_t Service = 0x004533C0;
inline constexpr std::uintptr_t ServiceSaveReceiver = 0x004533F9;
inline constexpr std::size_t Meters = 0x2E0;
inline constexpr std::size_t UnseenTime = 0x198;
inline constexpr std::size_t NearestCopUnseenTime = 0x19C;
inline constexpr std::uintptr_t OutputArguments = 0x0045407A;
inline constexpr std::uintptr_t LoadReceiver = 0x004540C7;
inline constexpr std::uintptr_t NativeUnseenReset = 0x00454008;
inline constexpr std::uintptr_t CheckEscapedOutput = 0x004542F5;
inline constexpr std::uintptr_t SetEscapedState = 0x004542FC;
inline constexpr std::uintptr_t CheckArrestOutput = 0x00454366;
inline constexpr std::uintptr_t SetArrestedState = 0x00454388;
inline constexpr std::uintptr_t CopSeenTimerReset = 0x00BDB80C;
inline constexpr std::uintptr_t LoadCopSeenTimerReset = 0x0043376E;
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit_meters
