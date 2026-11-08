#pragma once

#include <NFSMODSDK/Core/Vector3.h>
#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
struct VehiclePaintDescription;
} // namespace NFSMODSDK::MW05

namespace NFSMODSDK::MW05::native
{
struct VoiceActorPair
{
    std::uint32_t unitId;
    native::EAXCop* actor;
};

// The game owns these objects: never allocate or copy one.
struct SoundAI
{
    std::uint8_t m_unknown0[0x2C];
    std::uint8_t mActivityInterface[0x28]; // Sim::IActivity subobject and following state.
    std::uint32_t mFlags;
    std::uint8_t m_unknown58[0x4];
    VoiceActorPair* mActorMapBegin;
    VoiceActorPair* mActorMapEnd;
    VoiceActorPair* mActorMapCapacity;
    std::uint8_t m_unknown68[0x4];
    int* mFreeVoicesBegin;
    int* mFreeVoicesEnd;
    std::uint8_t m_unknown74[0x64];
    SpeechDispatcher* mDispatch;
    EAXCop* mLeader;
    std::uint8_t m_unknownE0[0x20];
    EAXCop* mLatestCop;
    int mHeat;
    float mPerpSpeedMph;
    Vector3 mPosition;
    std::uint8_t m_unknown118[0xC];
    Vector3 mHeading;
    IPursuit* mPursuit;
    IPursuit* mAiPursuit;
    int mFocus;
    float mNearestCopDistance;
    float mPursuitDuration;
    std::uint8_t m_unknown144[0x4];
    std::uint16_t mCopObservationCount;
    std::uint8_t m_unknown14A[0x1E];
    std::uint8_t mPerpAttributes[0x8];
    void* mModelAttributes;
    std::uint8_t m_unknown174[0x30];
    int mDirection;
    int mStreet;
    std::uint8_t m_unknown1AC[0x28];
    int mPursuitState;
    std::uint8_t m_unknown1D8[0x24];
    SetupFlow* mSetupFlow;
    StrategyFlow* mStrategyFlow;
    void* mFlow204; // Vtable 0x8B259C; not identified yet.
    RoadblockFlow* mRoadblockFlow; // Vtable 0x8B1F28.
    std::uint8_t m_unknown20C[0x24];
    MW05::VehiclePaintDescription* mPaintDescription;
    std::uint8_t m_unknown234[0x24];
};

static_assert(sizeof(SoundAI) == 0x258);
static_assert(offsetof(SoundAI, mActivityInterface) == 0x2C);
static_assert(offsetof(SoundAI, mFlags) == 0x54);
static_assert(offsetof(SoundAI, mActorMapBegin) == 0x5C);
static_assert(offsetof(SoundAI, mFreeVoicesBegin) == 0x6C);
static_assert(offsetof(SoundAI, mDispatch) == 0xD8);
static_assert(offsetof(SoundAI, mLatestCop) == 0x100);
static_assert(offsetof(SoundAI, mPosition) == 0x10C);
static_assert(offsetof(SoundAI, mHeading) == 0x124);
static_assert(offsetof(SoundAI, mPursuit) == 0x130);
static_assert(offsetof(SoundAI, mPursuitDuration) == 0x140);
static_assert(offsetof(SoundAI, mCopObservationCount) == 0x148);
static_assert(offsetof(SoundAI, mPerpAttributes) == 0x168);
static_assert(offsetof(SoundAI, mModelAttributes) == 0x170);
static_assert(offsetof(SoundAI, mDirection) == 0x1A4);
static_assert(offsetof(SoundAI, mStreet) == 0x1A8);
static_assert(offsetof(SoundAI, mPursuitState) == 0x1D4);
static_assert(offsetof(SoundAI, mSetupFlow) == 0x1FC);
static_assert(offsetof(SoundAI, mRoadblockFlow) == 0x208);
static_assert(offsetof(SoundAI, mPaintDescription) == 0x230);

struct EAXCop
{
    std::uint8_t m_unknown0[0xC];
    int mVoiceId; // Set by the constructor from the SoundAI free-voice list; 9 is Cross.
    std::uint8_t m_unknown10[0x1C];
    float mDistance;
    std::uint8_t m_unknown30[0x5];
    bool mActive;
    bool mHasSight;
    std::uint8_t m_unknown37[0x3D];
};

static_assert(sizeof(EAXCop) == 0x74);
static_assert(offsetof(EAXCop, mVoiceId) == 0xC);
static_assert(offsetof(EAXCop, mDistance) == 0x2C);
static_assert(offsetof(EAXCop, mActive) == 0x35);
static_assert(offsetof(EAXCop, mHasSight) == 0x36);
} // namespace NFSMODSDK::MW05::native
