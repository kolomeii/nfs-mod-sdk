#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

// Pursuit composition. Evidence: disassembly/records/pursuit-levels.md.
namespace NFSMODSDK::UC08::pursuit_levels
{
namespace address
{
// AIPursuit constructor: FindAttribCollection(ConfigurationClass, DefaultConfiguration)
// (cdecl, caller cleanup 8) -> Attrib instance at layout::Configuration.
inline constexpr std::uintptr_t FindConfigurationSequence = 0x0044F06E;
inline constexpr std::uintptr_t FindConfigurationCall = 0x0044F079;
} // namespace address

namespace layout
{
inline constexpr std::size_t Level = 0x110; // pursuitlevels row chosen by int(heat)
inline constexpr std::size_t Configuration = 0x118;
} // namespace layout

inline constexpr unsigned ConfigurationClass = 0xD6D4330B; // class name not recovered
inline constexpr unsigned DefaultConfiguration = 0xEEC2271A; // "default"

// 0x0044F06E..0x0044F089: push ebx; push default; push class; call FindAttribCollection;
// add esp,8; push eax; mov ecx,edi; call Attrib instance constructor.
inline constexpr std::array<unsigned char, 27> FindConfigurationSignature = {
    0x53, 0x68, 0x1A, 0x27, 0xC2, 0xEE, 0x68, 0x0B, 0x33, 0xD4, 0xD6, 0xE8, 0x72, 0x59,
    0x01, 0x00, 0x83, 0xC4, 0x08, 0x50, 0x8B, 0xCF, 0xE8, 0xD7, 0x3B, 0x01, 0x00};
} // namespace NFSMODSDK::UC08::pursuit_levels
