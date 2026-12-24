#pragma once

#include <array>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::input
{
// Compare the call from device destruction; identical list-removal bodies also exist elsewhere.
inline constexpr std::uintptr_t UnregisterQueue = 0x006970D0;
inline constexpr std::uintptr_t UnregisterQueueCall = 0x0069C2D9;
inline constexpr std::array<unsigned char, 12> UnregisterQueuePrefix = {
    0xA1, 0x7C, 0xBA, 0xD3, 0x00, 0x56, 0x8B, 0x35, 0x74, 0xBA, 0xD3, 0x00};

// Same local frame and stack cookie, with the cookie stored at a new address.
inline constexpr std::uintptr_t FormatKeyName = 0x006771B0;
inline constexpr std::array<unsigned char, 11> FormatKeyNamePrefix = {
    0x81, 0xEC, 0x0C, 0x02, 0x00, 0x00, 0xA1, 0x88, 0x1C, 0xD6, 0x00};

// The two calls after writes to +0x370 and the extra caller at 566CA4h identify the backup routine.
inline constexpr std::uintptr_t BackupBindings = 0x00556080;
inline constexpr std::array<std::uintptr_t, 3> BackupBindingsCalls = {
    0x0055629F, 0x005562C5, 0x00566CA4};
inline constexpr std::array<unsigned char, 11> BackupBindingsPrefix = {
    0x51, 0x53, 0x55, 0x57, 0x8B, 0xF9, 0xE8, 0x95, 0xC0, 0x12, 0x00};

// Static bootstrap address inventory. Prefixes verify disk identity, not hook overwrite length or ABI.
inline constexpr std::uintptr_t BeginRebindCall = 0x0055615F;
inline constexpr std::uintptr_t GetManager = 0x00682120;
inline constexpr std::array<unsigned char, 11> GetManagerBootstrapPrefix = {
    0xB8, 0x01, 0x00, 0x00, 0x00, 0x84, 0x05, 0x78, 0x49, 0xDA, 0x00};
inline constexpr std::uintptr_t UpdateManager = 0x0069D460;
inline constexpr std::array<unsigned char, 8> UpdateManagerBootstrapPrefix = {
    0x56, 0x8B, 0xF1, 0x80, 0x3E, 0x00, 0x74, 0x3A};
inline constexpr std::uintptr_t UpdateQueues = 0x0069D240;
inline constexpr std::array<unsigned char, 9> UpdateQueuesBootstrapPrefix = {
    0x53, 0x56, 0x8B, 0xF1, 0xE8, 0x67, 0x9A, 0xFD, 0xFF};
inline constexpr std::uintptr_t Enqueue = 0x0069A240;
inline constexpr std::array<unsigned char, 9> EnqueueBootstrapPrefix = {
    0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C, 0x8B, 0x47, 0x04};
inline constexpr std::uintptr_t ResetQueue = 0x0068B9E0;
inline constexpr std::array<unsigned char, 11> ResetQueueBootstrapPrefix = {
    0x33, 0xC0, 0x89, 0x41, 0x04, 0xC7, 0x41, 0x08, 0xFF, 0xFF, 0xFF};
inline constexpr std::uintptr_t UpdateMappings = 0x0069CBB0;
inline constexpr std::array<unsigned char, 9> UpdateMappingsBootstrapPrefix = {
    0x83, 0xEC, 0x14, 0x53, 0x57, 0x8B, 0xF9, 0x33, 0xDB};
inline constexpr std::uintptr_t InitializeDevice = 0x0069A930;
inline constexpr std::array<unsigned char, 8> InitializeDeviceBootstrapPrefix = {
    0x83, 0xEC, 0x0C, 0x55, 0x8B, 0xE9, 0x33, 0xC0};
inline constexpr std::uintptr_t UpdateDevice = 0x0069AAC0;
inline constexpr std::array<unsigned char, 9> UpdateDeviceBootstrapPrefix = {
    0x83, 0xEC, 0x0C, 0x55, 0x57, 0x8B, 0xF9, 0x33, 0xED};
inline constexpr std::uintptr_t DeviceSuppressed = 0x0074BAE0;
inline constexpr std::array<unsigned char, 10> DeviceSuppressedBootstrapPrefix = {
    0xA1, 0x48, 0x2E, 0xDF, 0x00, 0x85, 0xC0, 0x0F, 0x95, 0xC0};
inline constexpr std::uintptr_t KeyValue = 0x00677BC0;
inline constexpr std::array<unsigned char, 8> KeyValueBootstrapPrefix = {
    0x8B, 0x0D, 0x94, 0x39, 0xDA, 0x00, 0x85, 0xC9};
inline constexpr std::uintptr_t GetKeyName = 0x006773E0;
inline constexpr std::array<unsigned char, 9> GetKeyNameBootstrapPrefix = {
    0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10, 0x83, 0xFF, 0x01};
inline constexpr std::uintptr_t GetControlCount = 0x006963F0;
inline constexpr std::array<unsigned char, 5> GetControlCountBootstrapPrefix = {
    0x83, 0x7C, 0x24, 0x04, 0x01};
inline constexpr std::uintptr_t GetBinding = 0x00677840;
inline constexpr std::array<unsigned char, 9> GetBindingBootstrapPrefix = {
    0x83, 0x7C, 0x24, 0x04, 0x01, 0x75, 0x04, 0x33, 0xC0};
inline constexpr std::uintptr_t GetControlLabel = 0x00676DD0;
inline constexpr std::array<unsigned char, 11> GetControlLabelBootstrapPrefix = {
    0x8B, 0x44, 0x24, 0x04, 0x8B, 0x0C, 0xC5, 0xA0, 0x39, 0xDA, 0x00};
inline constexpr std::uintptr_t BeginRebind = 0x00677780;
inline constexpr std::array<unsigned char, 11> BeginRebindBootstrapPrefix = {
    0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x01, 0x8B, 0x54, 0x24, 0x10};
inline constexpr std::uintptr_t ClearBinding = 0x00677880;
inline constexpr std::array<unsigned char, 9> ClearBindingBootstrapPrefix = {
    0x33, 0xD2, 0x83, 0x7C, 0x24, 0x04, 0x01, 0x75, 0x0B};
inline constexpr std::uintptr_t KeyboardDefaults = 0x00677640;
inline constexpr std::array<unsigned char, 10> KeyboardDefaultsBootstrapPrefix = {
    0xB9, 0xAC, 0x39, 0xDA, 0x00, 0xB8, 0xA8, 0x7F, 0xD3, 0x00};
inline constexpr std::uintptr_t AssignBinding = 0x006779B0;
inline constexpr std::array<unsigned char, 10> AssignBindingBootstrapPrefix = {
    0x83, 0xEC, 0x08, 0x8B, 0x44, 0x24, 0x0C, 0x8B, 0x50, 0x04};
inline constexpr std::uintptr_t DestroyOptions = 0x005668F0;
inline constexpr std::array<unsigned char, 9> DestroyOptionsBootstrapPrefix = {
    0x56, 0x8B, 0xF1, 0xC7, 0x06, 0xA4, 0xAC, 0xBE, 0x00};
inline constexpr std::uintptr_t StoreSettings = 0x0052E440;
inline constexpr std::array<unsigned char, 8> StoreSettingsBootstrapPrefix = {
    0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x6A, 0xFF};
inline constexpr std::uintptr_t Allocate = 0x005F6340;
inline constexpr std::array<unsigned char, 12> AllocateBootstrapPrefix = {
    0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C, 0x81, 0xFD, 0x00, 0x04, 0x00, 0x00};
inline constexpr std::uintptr_t ActionName = 0x005F5D20;
inline constexpr std::array<unsigned char, 8> ActionNameBootstrapPrefix = {
    0x56, 0x8B, 0x71, 0x0C, 0x85, 0xF6, 0x74, 0x1D};
inline constexpr std::uintptr_t HashChannelName = 0x005F5050;
inline constexpr std::array<unsigned char, 8> HashChannelNameBootstrapPrefix = {
    0x8B, 0x54, 0x24, 0x04, 0x85, 0xD2, 0x74, 0x27};
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::input
