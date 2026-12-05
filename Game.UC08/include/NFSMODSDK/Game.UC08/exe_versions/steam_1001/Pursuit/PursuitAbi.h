#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit
{

// Static bootstrap address inventory. Prefixes verify disk identity, not hook overwrite length or ABI.
inline constexpr std::uintptr_t RefreshTarget = 0x004088F0;
inline constexpr std::array<unsigned char, 7> RefreshTargetBootstrapPrefix = {
    0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x2C, 0x00};
inline constexpr std::uintptr_t ResetTarget = 0x00408850;
inline constexpr std::array<unsigned char, 8> ResetTargetBootstrapPrefix = {
    0x33, 0xC0, 0x88, 0x41, 0x2C, 0x88, 0x41, 0x40};
inline constexpr std::uintptr_t EvaluateCandidate = 0x00428060;
inline constexpr std::array<unsigned char, 7> EvaluateCandidateBootstrapPrefix = {
    0x6A, 0xFF, 0x68, 0x88, 0x1B, 0xB9, 0x00};
inline constexpr std::uintptr_t StartPlayerPursuit = 0x0043E260;
inline constexpr std::array<unsigned char, 6> StartPlayerPursuitBootstrapPrefix = {
    0x83, 0xEC, 0x58, 0xF3, 0x0F, 0x2A};
inline constexpr std::uintptr_t SetVehiclePursuit = 0x00425770;
inline constexpr std::array<unsigned char, 6> SetVehiclePursuitBootstrapPrefix = {
    0x56, 0x8B, 0xF1, 0x8B, 0x46, 0xE8};
inline constexpr std::uintptr_t AttachPursuit = 0x00447900;
inline constexpr std::array<unsigned char, 7> AttachPursuitBootstrapPrefix = {
    0x6A, 0xFF, 0x68, 0xBF, 0x32, 0xB9, 0x00};
inline constexpr std::uintptr_t BeginCopPursuit = 0x0041A710;
inline constexpr std::array<unsigned char, 7> BeginCopPursuitBootstrapPrefix = {
    0x8B, 0x44, 0x24, 0x08, 0x56, 0x8B, 0xF1};
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit
