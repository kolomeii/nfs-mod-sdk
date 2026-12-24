#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::radar_detector
{
inline constexpr std::uintptr_t Vtable = 0x00BF92B0;
inline constexpr std::size_t UpdateSlot = 0x04;
inline constexpr std::uintptr_t Update = 0x005CAE90;
inline constexpr std::uintptr_t UpdateReturn = 0x005CB027;
inline constexpr std::uintptr_t ReadFloat = 0x00519380;
inline constexpr std::uintptr_t ReadFloatReturn = 0x005193D6;
inline constexpr std::uintptr_t ReadIntervalCall = 0x005CAF44;
inline constexpr std::uintptr_t ReadCooldownCall = 0x005CAF13;
inline constexpr std::uintptr_t DetectionRange = 0x00D2A168;
inline constexpr std::uintptr_t ReadDetectionRange = 0x0052B580;
inline constexpr std::uintptr_t IntervalProviderCall = 0x0052D617;
inline constexpr std::uintptr_t IntervalProvider = 0x0052B520;
inline constexpr std::uintptr_t DispatchTable = 0x0052D63C;
inline constexpr unsigned DispatchFirstField = 0x2328;
inline constexpr std::uintptr_t IntervalCase = 0x0052D610;
inline constexpr std::uintptr_t NormalizeDistance = 0x0052B71A;
inline constexpr std::array<unsigned char, 7> UpdatePrefix = {0x83, 0xEC, 0x24, 0x56, 0x57, 0x6A, 0xFF};
inline constexpr std::array<unsigned char, 6> ReadFloatPrefix = {0x80, 0x79, 0x49, 0x00, 0x74, 0x15};
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::radar_detector
