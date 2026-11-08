#pragma once

#include <NFSMODSDK/Game.MW05/AI/AIGoal.h>
#include <NFSMODSDK/Game.MW05/AI/AIAction.h>
#include <NFSMODSDK/Game.MW05/AI/AITargetKind.h>
#include <NFSMODSDK/Core/Vector3.h>
#include <NFSMODSDK/Game.MW05/Common.h>

#include <cstdint>
#include <optional>

namespace NFSMODSDK::MW05
{
// A value snapshot. Unreadable data, absent objects and unrecognized hashes
// are distinct; native AIGoalNone/AIActionNone are real catalog entries.
struct AIState
{
    bool goalAvailable = false;
    bool hasGoal = false;
    std::uint32_t goalHash = 0;
    std::optional<AIGoal> goal;
    bool actionAvailable = false;
    bool hasAction = false;
    std::uint32_t actionHash = 0;
    std::optional<AIAction> action;
    AITargetKind targetKind = AITargetKind::Unknown;
    bool positionAvailable = false;
    Vector3 targetPosition{};
    // Borrowed; null for positional or non-vehicle targets.
    native::IVehicle* targetVehicle = nullptr;
};
} // namespace NFSMODSDK::MW05
