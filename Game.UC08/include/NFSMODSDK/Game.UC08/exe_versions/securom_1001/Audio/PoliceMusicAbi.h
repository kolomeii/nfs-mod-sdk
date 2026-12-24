#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::police_music
{
namespace address
{
inline constexpr std::uintptr_t LogicVtable = 0x00BE3AAC;
inline constexpr std::uintptr_t PlaybackVtable = 0x00BE38C8;
inline constexpr std::uintptr_t TickSlot = 0x00BE3AB8;
inline constexpr std::uintptr_t Tick = 0x00497840;
inline constexpr std::uintptr_t Dispatch = 0x00497830;
inline constexpr std::uintptr_t ChangeState = 0x00497870;
inline constexpr std::uintptr_t ChangeStateExit = 0x00497890;
inline constexpr std::uintptr_t Terminal = 0x00480020;
inline constexpr std::uintptr_t TerminalComplete = 0x004800CE;
inline constexpr std::uintptr_t Ready = 0x004AE2A0;
inline constexpr std::uintptr_t PostChase = 0x00493740;
inline constexpr std::uintptr_t ChaseTerminate = 0x004761A0;
inline constexpr std::uintptr_t PlaybackTickCall = 0x004A3D3C;
inline constexpr std::uintptr_t PlaybackContextCopy = 0x004A3AF7;
inline constexpr std::uintptr_t PlaybackIdleContextInit = 0x004AC38F;
inline constexpr std::uintptr_t PlaybackFlags = 0x00D97B68;
inline constexpr std::uintptr_t PlaybackRequestService = 0x00496BD0;
inline constexpr std::uintptr_t PlaybackStopRequest = 0x00496C36;
inline constexpr std::uintptr_t PlaybackCueQueue = 0x00496CBE;
inline constexpr std::uintptr_t PlaybackCueQueueCount = 0x00496D41;
inline constexpr std::uintptr_t PlaybackCueRequest = 0x00496D47;
inline constexpr std::uintptr_t ConsumeCueRequest = 0x0049D0D0;
inline constexpr std::uintptr_t ConsumeModeRequest = 0x0049D110;
} // namespace address
namespace layout
{
inline constexpr std::size_t State = 0x04;
inline constexpr std::size_t Owner = 0x20;
inline constexpr std::size_t Logic = 0x30;
inline constexpr std::size_t Dispatch = 0x08;
inline constexpr std::size_t ChangeState = 0x18;
inline constexpr std::size_t PlaybackPursuitContext = 0x2E0;
inline constexpr std::size_t QueuedCueCount = 0x44;
} // namespace layout
// Terminal event 12 clears native chase flags and returns to Ready.
// PostChase event 0 exits through the original cleanup and returns to Ready.
inline constexpr int CompleteTerminal = 12;
inline constexpr int LeavePostChase = 0;
inline constexpr unsigned IdlePursuitContext = 2;
inline constexpr unsigned PendingCueRequest = 0x04;
inline constexpr unsigned PendingModeRequest = 0x08;
inline constexpr unsigned PendingStopRequest = 0x20;
inline constexpr unsigned PendingPlaybackRequests = PendingCueRequest | PendingModeRequest | PendingStopRequest;
inline constexpr std::array<std::uintptr_t, 15> PursuitStates = {
    0x00496DB0,        0x00493430, 0x00491240, 0x0048DFC0, 0x00487860, 0x00480230, 0x00492C80,
    0x00490F40,        0x00492FF0, 0x00493280, 0x0048DE20, 0x004876C0, 0x00494900, address::ChaseTerminate,
    address::PostChase};
inline constexpr std::array<vehicle::EntrySignature, 17> EntrySignatures = {{
    {address::Tick, {0x8B, 0x41, 0x04, 0x83, 0x41, 0x0C, 0x01, 0x6A, 0xFF, 0xFF, 0xD0, 0xC3}, 12},
    {address::Dispatch, {0x8B, 0x51, 0x04, 0xFF, 0xE2}, 5},
    {address::ChangeState, {0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x04, 0x6A, 0xFE, 0xFF, 0xD0}, 10},
    {address::ChangeStateExit, {0xC7, 0x46, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x5E, 0xC2, 0x04, 0x00}, 11},
    {address::Terminal, {0x8B, 0x44, 0x24, 0x04, 0x56, 0x83, 0xC0, 0x03}, 8},
    {address::TerminalComplete, {0x8B, 0x0D, 0x68, 0x7B, 0xD9, 0x00, 0x81, 0xE1, 0x6F, 0x60, 0xE8, 0xFF}, 12},
    {address::Ready, {0x8B, 0x44, 0x24, 0x04, 0x83, 0xC0, 0x02, 0x83}, 8},
    {address::PlaybackTickCall, {0x8B, 0x4E, 0x30, 0x8B, 0x11, 0x8B, 0x42, 0x0C, 0xFF, 0xD0}, 10},
    {address::PlaybackContextCopy, {0x8B, 0x88, 0xE8, 0x01, 0x00, 0x00, 0x89, 0x8E, 0xE0, 0x02, 0x00, 0x00}, 12},
    {address::PlaybackIdleContextInit, {0xC7, 0x86, 0xE0, 0x02, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00}, 10},
    {address::PlaybackRequestService, {0x51, 0x57, 0x8B, 0xF9, 0x8B, 0x4F, 0x58}, 7},
    {address::PlaybackStopRequest, {0xA1, 0x68, 0x7B, 0xD9, 0x00, 0xC1, 0xE8, 0x05, 0xA8, 0x01}, 10},
    {address::PlaybackCueQueue, {0x8D, 0x48, 0x3C, 0x39, 0x09}, 5},
    {address::PlaybackCueQueueCount, {0x83, 0x78, 0x44, 0x00}, 4},
    {address::PlaybackCueRequest, {0xA1, 0x68, 0x7B, 0xD9, 0x00, 0xC1, 0xE8, 0x02, 0xA8, 0x01}, 10},
    {address::ConsumeCueRequest, {0xF6, 0x05, 0x68, 0x7B, 0xD9, 0x00, 0x04}, 7},
    {address::ConsumeModeRequest, {0xF6, 0x05, 0x68, 0x7B, 0xD9, 0x00, 0x08}, 7},
}};
} // namespace NFSMODSDK::UC08::police_music
