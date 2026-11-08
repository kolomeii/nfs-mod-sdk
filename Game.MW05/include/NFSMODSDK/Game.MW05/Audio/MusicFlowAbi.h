#pragma once
#include <cstdint>

namespace NFSMODSDK::MW05::abi
{
struct MusicFlow final
{
    static constexpr std::uintptr_t MusicFlowHeapScanBegin = 0x01000000u;
    static constexpr std::uintptr_t MusicFlowHeapScanEnd = 0x10000000u;
    static constexpr std::uint32_t DefaultPursuitMusicEvent = 0x016E7282u;
};
} // namespace NFSMODSDK::MW05::abi
