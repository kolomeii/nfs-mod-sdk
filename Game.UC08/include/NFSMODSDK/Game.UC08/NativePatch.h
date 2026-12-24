#pragma once

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08
{
bool PatchWord(std::uintptr_t address, std::uint32_t expected, std::uint32_t replacement);
bool PatchPublishDisplacement(std::uintptr_t address, std::uint32_t expected, std::uint32_t replacement);

struct NativePatch
{
    enum class Kind
    {
        Pointer,
        AddressOperand,
        CallOperand,
        JumpOperand
    };

    static NativePatch Pointer(std::uintptr_t preferredSlot, std::uintptr_t preferredTarget,
                               std::uintptr_t replacement);
    // Absolute function address embedded in an instruction, possibly unaligned.
    // The caller verifies the containing instruction before publication.
    static NativePatch AddressOperand(std::uintptr_t preferredOperand, std::uintptr_t preferredTarget,
                                      std::uintptr_t replacement);
    static NativePatch Call(std::uintptr_t preferredCall, std::uintptr_t preferredTarget, std::uintptr_t replacement);
    static NativePatch Jump(std::uintptr_t preferredJump, std::uintptr_t preferredTarget, std::uintptr_t replacement);
    bool Matches() const;
    bool Apply(bool install) const;
    // Validate the full set and publish it during a single pause of the other game threads.
    static bool Publish(const NativePatch* patches, std::size_t count);

    std::uintptr_t address;
    std::uint32_t before;
    std::uint32_t after;
    Kind kind;
};
} // namespace NFSMODSDK::UC08
