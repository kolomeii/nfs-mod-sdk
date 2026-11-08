#pragma once

#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05::native
{
// Offsets are relative to the IVehicleAI interface, which sits at AIVehicle+0x4C.
struct AIAction
{
    std::uint8_t m_unknown0[0x38];
    std::uint32_t mName;
};

struct AIGoal
{
    std::uint8_t m_unknown0[0x4];
    AIAction* mCurrentAction;
};

// Partial layout: the game owns these objects, so never allocate or copy one.
struct IVehicleAI
{
    std::uint8_t m_unknown0[0x54];
    AITarget* mTarget;
    std::uint8_t m_unknown58[0x14];
    AIGoal* mCurrentGoal;
    IPursuit* mPursuit;
    std::uint8_t m_unknown74[0x4];
    std::uint32_t mGoalName;
};

static_assert(offsetof(AIGoal, mCurrentAction) == 0x4);
static_assert(offsetof(AIAction, mName) == 0x38);
static_assert(offsetof(IVehicleAI, mTarget) == 0x54);
static_assert(offsetof(IVehicleAI, mCurrentGoal) == 0x6C);
static_assert(offsetof(IVehicleAI, mPursuit) == 0x70);
static_assert(offsetof(IVehicleAI, mGoalName) == 0x78);
} // namespace NFSMODSDK::MW05::native
