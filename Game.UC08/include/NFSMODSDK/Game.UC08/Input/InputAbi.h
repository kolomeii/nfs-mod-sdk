#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::input
{
// FEControllerOptionsScreenPC reserves 30 pairs of 12-byte bindings at +0x98.
inline constexpr unsigned KeyboardRows = 20;
inline constexpr unsigned MaxCustomActions = 10;
inline constexpr unsigned StockChannels = 70;
inline constexpr unsigned ChannelCapacity = 256;
inline constexpr unsigned ChannelValueKind = 1;
inline constexpr unsigned Keyboard = 1;
inline constexpr unsigned Unbound = 0;
inline constexpr unsigned Analog = 0;
inline constexpr unsigned Press = 1;
inline constexpr unsigned Release = 2;
inline constexpr unsigned MaxQueues = 32;

namespace address
{
inline constexpr std::uintptr_t QueueList = 0x00D45054;
inline constexpr std::uintptr_t QueueCount = 0x00D4505C;
inline constexpr std::uintptr_t GetManager = 0x00682130;
inline constexpr std::uintptr_t UpdateManager = 0x0069D430;
inline constexpr std::uintptr_t UpdateQueues = 0x0069D210;
inline constexpr std::array<std::uintptr_t, 2> UpdateQueueCalls = {0x0069D44F, 0x0069D516};
inline constexpr std::uintptr_t Enqueue = 0x0069A210;
inline constexpr std::array<std::uintptr_t, 4> EnqueueCalls = {0x0069A394, 0x0069C4AD, 0x0069C51F, 0x0069CD11};
inline constexpr std::uintptr_t ResetQueue = 0x0068B9C0;
inline constexpr std::array<std::uintptr_t, 11> ResetQueueCalls = {0x004343C3, 0x00592BB8, 0x005D5232, 0x0069A1DC,
                                                                   0x0069A1FE, 0x0069A2A1, 0x0069A2BF, 0x0069A2DD,
                                                                   0x0083175D, 0x0083179E, 0x00833C87};
inline constexpr std::uintptr_t UnregisterQueue = 0x006970A0;
inline constexpr std::uintptr_t UnregisterQueueCall = 0x0069C289;
inline constexpr std::uintptr_t UpdateMappings = 0x0069CB80;
inline constexpr std::uintptr_t UpdateMappingsCall = 0x0069D25A;
inline constexpr std::uintptr_t InitializeDevice = 0x0069A900;
inline constexpr std::uintptr_t InitializeDeviceSlot = 0x00C0E400;
inline constexpr std::uintptr_t UpdateDevice = 0x0069AA90;
inline constexpr std::uintptr_t DeviceSuppressed = 0x0074B860;
inline constexpr std::uintptr_t DeviceSuppressionOwner = 0x00E05B60;
inline constexpr std::uintptr_t KeyValue = 0x00677BD0;
inline constexpr std::uintptr_t KeyboardDevice = 0x00DB7714;
inline constexpr std::uintptr_t FormatKeyName = 0x006771D0;
inline constexpr std::uintptr_t GetKeyName = 0x00677400;
inline constexpr std::uintptr_t GetControlCount = 0x006963A0;
inline constexpr std::array<std::uintptr_t, 4> ControlCountCalls = {0x00555E2E, 0x005667C5, 0x0056697E, 0x0058BB31};
inline constexpr std::uintptr_t GetBinding = 0x00677860;
inline constexpr std::array<std::uintptr_t, 6> BindingCalls = {0x00555E63, 0x00555E8A, 0x0056680C,
                                                               0x005668AE, 0x005669B3, 0x005669DA};
inline constexpr std::array<std::uintptr_t, 2> KeyNameCalls = {0x0058BB69, 0x0058BB87};
inline constexpr std::uintptr_t GetControlLabel = 0x00676DF0;
inline constexpr std::uintptr_t ControlLabelCall = 0x0058BBBE;
inline constexpr std::uintptr_t LabelLanguageCall = 0x0058BC74;
inline constexpr std::uintptr_t BeginRebind = 0x006777A0;
inline constexpr std::uintptr_t BeginRebindJump = 0x004EC61E;
inline constexpr std::uintptr_t ClearBinding = 0x006778A0;
inline constexpr std::uintptr_t ClearBindingCall = 0x005560B2;
inline constexpr std::uintptr_t KeyboardDefaults = 0x00677660;
inline constexpr std::uintptr_t KeyboardDefaultsCall = 0x00566780;
inline constexpr std::uintptr_t AssignBinding = 0x006779C0;
inline constexpr std::array<std::uintptr_t, 16> AssignBindingCalls = {
    0x00682391, 0x006823C2, 0x00682423, 0x0068246A, 0x006824B5, 0x006824FC, 0x00682546, 0x00682594,
    0x006825EF, 0x00682634, 0x00682682, 0x006826CA, 0x00682717, 0x00682762, 0x006827AE, 0x00682860};
inline constexpr std::uintptr_t DestroyOptions = 0x005666C0;
inline constexpr std::uintptr_t DestroyOptionsSlot = 0x00BEBCFC;
inline constexpr std::uintptr_t OptionsSingleton = 0x00DAD240;
inline constexpr std::uintptr_t StoreSettings = 0x0052E520;
inline constexpr std::array<std::uintptr_t, 2> StoreSettingsCalls = {0x005989F8, 0x00598A1A};
inline constexpr std::uintptr_t Allocate = 0x005F6300;
inline constexpr std::uintptr_t MemoryPool = 0x00DB90A0;
inline constexpr std::uintptr_t ActionName = 0x005F5CE0;
inline constexpr std::uintptr_t HashChannelName = 0x005F50C0;
inline constexpr std::uintptr_t BackupBindings = 0x00555E10;
inline constexpr std::uintptr_t EnqueueActionNameCall = 0x0069A291;
} // namespace address

namespace layout
{
inline constexpr std::size_t QueueSerial = 0;
inline constexpr std::size_t QueuePort = 0x26C;
inline constexpr std::size_t QueueEnabled = 0x270;
inline constexpr std::size_t QueueMappings = 0x274;
inline constexpr std::size_t QueueContext = 0x288;
inline constexpr std::size_t QueueConnected = 0x290;
inline constexpr std::size_t QueueResetPending = 0x29C;
inline constexpr std::size_t ManagerDeviceCount = 4;
inline constexpr std::size_t ManagerDevices = 8;
inline constexpr std::size_t DeviceChannels = 0x18;
inline constexpr std::size_t DevicePrevious = 0x1C;
inline constexpr std::size_t DeviceCurrent = 0x20;
inline constexpr std::size_t DeviceSuppressed = 0x24;
inline constexpr std::size_t DeviceChannelCount = 0x1838;
inline constexpr std::size_t DeviceCapturing = 0x183C;
inline constexpr std::size_t CaptureDeviceType = 0x1840;
inline constexpr std::size_t CaptureController = 0x1844;
inline constexpr std::size_t CaptureSlot = 0x1848;
inline constexpr std::size_t CaptureChannel = 0x184C;
inline constexpr std::size_t OptionsDirty = 0x84;
inline constexpr std::size_t OptionsDeviceType = 0x370;
} // namespace layout
} // namespace NFSMODSDK::UC08::input

namespace NFSMODSDK::UC08::input
{
// Whole entry instructions from the supported disk image (relocations stripped).
struct EntrySignature
{
    std::uintptr_t address;
    std::array<unsigned char, 16> bytes;
    unsigned size;
};
inline constexpr std::array<EntrySignature, 26> EntrySignatures = {{
    {address::GetManager, {0xB8, 0x01, 0x00, 0x00, 0x00, 0x84, 0x05, 0xF8, 0x86, 0xDB, 0x00}, 11},
    {address::UpdateManager, {0x56, 0x8B, 0xF1, 0x80, 0x3E, 0x00, 0x74, 0x3A}, 8},
    {address::UpdateQueues, {0x53, 0x56, 0x8B, 0xF1, 0xE8, 0xB7, 0x9A, 0xFD, 0xFF}, 9},
    {address::Enqueue, {0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C, 0x8B, 0x47, 0x04}, 9},
    {address::ResetQueue, {0x33, 0xC0, 0x89, 0x41, 0x04, 0xFF, 0x25, 0xA8, 0x54, 0xD9, 0x01}, 11},
    {address::UnregisterQueue, {0xA1, 0x5C, 0x50, 0xD4, 0x00, 0x56, 0x8B, 0x35, 0x54, 0x50, 0xD4, 0x00}, 12},
    {address::UpdateMappings, {0x83, 0xEC, 0x14, 0x53, 0x57, 0x8B, 0xF9, 0x33, 0xDB}, 9},
    {address::InitializeDevice, {0x83, 0xEC, 0x0C, 0x55, 0x8B, 0xE9, 0x33, 0xC0}, 8},
    {address::UpdateDevice, {0x83, 0xEC, 0x0C, 0x55, 0x57, 0x8B, 0xF9, 0x33, 0xED}, 9},
    {address::DeviceSuppressed, {0xA1, 0xC8, 0x6B, 0xE0, 0x00, 0x85, 0xC0, 0x0F, 0x95, 0xC0}, 10},
    {address::KeyValue, {0x8B, 0x0D, 0x14, 0x77, 0xDB, 0x00, 0x85, 0xC9}, 8},
    {address::FormatKeyName, {0x81, 0xEC, 0x0C, 0x02, 0x00, 0x00, 0xA1, 0xB8, 0x59, 0xD7, 0x00}, 11},
    {address::GetKeyName, {0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10, 0x83, 0xFF, 0x01}, 9},
    {address::GetControlCount, {0xE9, 0x51, 0x0B, 0xEB, 0xFF}, 5},
    {address::GetBinding, {0x83, 0x7C, 0x24, 0x04, 0x01, 0x75, 0x04, 0x33, 0xC0}, 9},
    {address::GetControlLabel, {0x8B, 0x44, 0x24, 0x04, 0x8B, 0x0C, 0xC5, 0x20, 0x77, 0xDB, 0x00}, 11},
    {address::BeginRebind, {0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x01, 0x8B, 0x54, 0x24, 0x10}, 11},
    {address::ClearBinding, {0x33, 0xD2, 0x83, 0x7C, 0x24, 0x04, 0x01, 0x75, 0x0B}, 9},
    {address::KeyboardDefaults, {0xB9, 0x2C, 0x77, 0xDB, 0x00, 0xB8, 0x88, 0x15, 0xD4, 0x00}, 10},
    {address::AssignBinding, {0x83, 0xEC, 0x08, 0x8B, 0x44, 0x24, 0x0C, 0x8B, 0x50, 0x04}, 10},
    {address::DestroyOptions, {0x56, 0x8B, 0xF1, 0xC7, 0x06, 0xC4, 0xBC, 0xBE, 0x00}, 9},
    {address::StoreSettings, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x6A, 0xFF}, 8},
    {address::Allocate, {0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C, 0xFF, 0x25, 0xC8, 0x90, 0xD9, 0x01}, 12},
    {address::ActionName, {0x56, 0x8B, 0x71, 0x0C, 0x85, 0xF6, 0x74, 0x1D}, 8},
    {address::HashChannelName, {0x8B, 0x54, 0x24, 0x04, 0x85, 0xD2, 0x74, 0x27}, 8},
    {address::BackupBindings, {0x51, 0x53, 0x55, 0x57, 0x8B, 0xF9, 0xE8, 0x15, 0xC3, 0x12, 0x00}, 11},
}};
} // namespace NFSMODSDK::UC08::input
