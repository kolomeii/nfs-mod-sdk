#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::police_radio
{
// AddCop: EBX retains the IVehicle argument; EAX holds its collection key.
inline constexpr std::uintptr_t AddCop = 0x007DCCF0;
inline constexpr std::uintptr_t FederalVehicleCompare = 0x007DCD74;
inline constexpr std::uintptr_t AddCopVehicleArgument = 0x007DCD19;
inline constexpr std::array<unsigned char, 5> AddCopVehicleArgumentBytes = {0x8B, 0x5C, 0x24, 0x5C, 0x8B};
inline constexpr std::array<unsigned char, 20> FederalCollectionRead = {
    0x8B, 0x13, 0x8B, 0xF0, 0x8B, 0x42, 0x6C, 0x8B, 0xCB, 0x89,
    0x74, 0x24, 0x30, 0xC6, 0x44, 0x24, 0x17, 0x00, 0xFF, 0xD0};
inline constexpr std::size_t VehicleKeySlot = 0x74;

// SoundAI::UpdateParticipants looks up, adds and removes CopVoiceActor by simable owner.
inline constexpr std::uintptr_t FindActorCall = 0x007E100E;
inline constexpr std::uintptr_t AddCopCall = 0x007E13EB;
inline constexpr std::uintptr_t RemoveCopCall = 0x007E145E;
inline constexpr std::uintptr_t RemoveCop = 0x007D3760;
inline constexpr std::uintptr_t CopVoiceVtable = 0x00C25F44;
inline constexpr std::uintptr_t UpdateCopVoice = 0x007CECF0;
inline constexpr std::uintptr_t SetCopVoiceActive = 0x007CC050;
inline constexpr std::uintptr_t SetCopVoicePursuing = 0x007C9720;
inline constexpr std::uintptr_t SetCopVoiceSight = 0x007CBED0;
inline constexpr std::uintptr_t SetCopVoiceTargetPosition = 0x007CBF10;
// 7E0628..7E065F checks banks 09/10 before calling the native FBIEngage submission.
inline constexpr std::size_t IsFederalSlot = 0x1E0;
inline constexpr std::size_t EngageSlot = 0x16C;
inline constexpr std::uintptr_t IsFederal = 0x007C9EA0;
inline constexpr std::uintptr_t Engage = 0x007D9CF0;
inline constexpr std::uintptr_t EngageDescriptor = 0x00D552C0;
inline constexpr std::uintptr_t BackupArrives = 0x007D9C50;
inline constexpr std::uintptr_t BackupArrivesDescriptor = 0x00D550C8;
inline constexpr std::uintptr_t BackupArrivesSubmit = 0x007D9C87;
inline constexpr std::array<unsigned char, 9> BackupArrivesPrefix = {0x83,0xEC,0x0C,0x56,0x8B,0xF1,0x8B,0x46,0x0C};
inline constexpr std::uintptr_t SubmitSpeech = 0x007D2410;
inline constexpr std::uintptr_t CheckSpeech = 0x007CCF20;
inline constexpr std::array<unsigned char, 7> CheckPrefix = {0x6A,0xFF,0x68,0x28,0x4F,0xBB,0x00};
inline constexpr std::array<std::uintptr_t, 6> CheckCalls = {
    0x007CD610, 0x007D2A03, 0x007D2B30, 0x007D2BAA, 0x007D528E, 0x007D550D};
// CopVoiceActor::CallForRB and DispatchVoiceActor::DispRBReply, 7DACBE / 7D8CFF.
// CopVoice 7D9B30, multiple-suspect branch takes just the speaker's bank.
inline constexpr std::uintptr_t MultipleSuspectsRequest = 0x00D55670;
inline constexpr std::uintptr_t MultipleSuspectsData = 0x01283514;
// CopVoiceActor 7DA029 / 7DA5FC submit the speaker bank and report variant.
inline constexpr std::uintptr_t ArrestRequest = 0x00D550B0;
inline constexpr std::uintptr_t ArrestData = 0x01284310;
inline constexpr std::uintptr_t FocusChangeRequest = 0x00D55030;
inline constexpr std::uintptr_t FocusChangeData = 0x0128326C;
inline constexpr std::uintptr_t BackupRequest = 0x00D550D8;
inline constexpr std::uintptr_t BackupRequestData = 0x01283724;
inline constexpr std::uintptr_t BackupReply = 0x00D550E8;
inline constexpr std::uintptr_t BackupReplyData = 0x01283504;
inline constexpr std::uintptr_t RoadblockRequest = 0x00D556D0;
inline constexpr std::uintptr_t RoadblockRequestData = 0x012837A4;
inline constexpr std::uintptr_t RoadblockReply = 0x00D556E0;
inline constexpr std::uintptr_t RoadblockReplyData = 0x012833C4;
inline constexpr std::uintptr_t DispatchVoiceVtable = 0x00C25EB4;
inline constexpr std::size_t RoadblockOfficer = 0xEC;
inline constexpr std::array<unsigned char, 7> SubmitPrefix = {0x6A,0xFF,0x68,0x19,0x55,0xBB,0x00};
inline constexpr std::size_t ActorBank = 0x0C;
inline constexpr std::array<unsigned char, 7> AddCopPrefix = {0x6A,0xFF,0x68,0xBB,0x57,0xBB,0x00};
inline constexpr std::array<unsigned char, 9> RemoveCopPrefix = {0x56,0x8B,0xF1,0x8B,0x46,0x54,0x2B,0x46,0x50};
inline constexpr std::array<unsigned char, 15> EngagePrefix = {
    0x51,0x8B,0x41,0x0C,0x51,0x68,0x64,0x37,0x28,0x01,0x68,0xC0,0x52,0xD5,0x00};
// Queued requests retain their actor until playback drains.
inline constexpr std::uintptr_t GameSpeech = 0x01283130;
inline constexpr std::uintptr_t GameSpeechVtable = 0x00C26684;
inline constexpr std::array<std::uintptr_t, 4> SpeechQueues = {0x01283884, 0x01283898, 0x012838AC, 0x012838C0};
}
