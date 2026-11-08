#pragma once

namespace NFSMODSDK::MW05
{
// Submitted means the native call ran, not that the simulation confirmed it.
enum class AICommandResult
{
    Submitted,
    Unsupported,
    InvalidUnit,
    InvalidTarget,
    InvalidContext,
};
} // namespace NFSMODSDK::MW05
