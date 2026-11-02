#pragma once

#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05::native
{
// Partial layout: the game owns this object, so never allocate or copy one.
struct AICopManager
{
    std::uint8_t m_unknown0[0x54];
    std::uint8_t mCopInterface[0x40]; // ICopMgr subobject and following state.
    int mActivePoliceCount;
    int mMaximumPoliceCount;
    std::uint8_t m_unknown9C[0x18];
    std::uint8_t mNoNewPursuitsOrCops;
    std::uint8_t m_unknownB5[0x3];
    int mSupportRequestCount;
    IPursuit* mSupportRequestPursuit;
    IVehicle* mPursuitRequestVehicle;
    std::uint8_t m_unknownC4[0x4];
    IVehicle** mPoliceRosterData;
    int mPoliceRosterCapacity;
    int mPoliceRosterCount;
    std::uint8_t m_unknownD4[0x6C];
    IActivity* mSpeechActivity;
};

static_assert(offsetof(AICopManager, mCopInterface) == 0x54);
static_assert(offsetof(AICopManager, mActivePoliceCount) == 0x94);
static_assert(offsetof(AICopManager, mNoNewPursuitsOrCops) == 0xB4);
static_assert(offsetof(AICopManager, mSupportRequestCount) == 0xB8);
static_assert(offsetof(AICopManager, mPursuitRequestVehicle) == 0xC0);
static_assert(offsetof(AICopManager, mPoliceRosterData) == 0xC8);
static_assert(offsetof(AICopManager, mSpeechActivity) == 0x140);
} // namespace NFSMODSDK::MW05::native
