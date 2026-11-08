#pragma once

#include <cstddef>
#include <cstdint>

#if defined(__GNUC__)
#define NFSMOD_NATIVE_CALLBACK __attribute__((force_align_arg_pointer))
#else
#define NFSMOD_NATIVE_CALLBACK
#endif

namespace NFSMODSDK::UC08::x86
{
inline constexpr unsigned char CallOpcode = 0xE8;
inline constexpr std::size_t CallLength = 5;
inline constexpr std::size_t CallOperand = 1;
inline constexpr unsigned char JumpOpcode = 0xE9;
inline constexpr std::size_t JumpLength = 5;
inline constexpr std::size_t JumpOperand = 1;
inline constexpr std::size_t WordSize = sizeof(std::uint32_t);
} // namespace NFSMODSDK::UC08::x86
