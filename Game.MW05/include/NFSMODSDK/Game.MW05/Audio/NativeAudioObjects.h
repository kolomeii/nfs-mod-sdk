#pragma once

#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class ActiveVehicleAudioComponent;
class AudioVoice;
class CARSFX_Component;
class CARSFX_Container;
class CARSFX_Context;
class CARSFX_Siren;
class PhysicsVehicle;
class SimulationClock;
class SirenMixerControls;
class VehicleAudioSnapshot;
class VehicleAudioState;
} // namespace NFSMODSDK::MW05

namespace NFSMODSDK::MW05::native
{
// Partial layouts behind the audio and simulation wrappers. The game owns these objects: never allocate or copy one.
struct PhysicsVehicle
{
    std::uint8_t m_unknown0[0x34];
    native::ISimable* mSimable;
};

static_assert(offsetof(PhysicsVehicle, mSimable) == 0x34);

struct SimulationClock
{
    std::uint8_t m_unknown0[0x18];
    float mFrameSeconds;
    float mScaledFrameSeconds;
    std::uint8_t m_unknown20[0x4];
    float mTimeScale;
};

static_assert(offsetof(SimulationClock, mFrameSeconds) == 0x18);
static_assert(offsetof(SimulationClock, mScaledFrameSeconds) == 0x1C);
static_assert(offsetof(SimulationClock, mTimeScale) == 0x24);

struct VehicleAudioState
{
    std::uint8_t m_unknown0[0x1F4];
    int mSirenMode;
    std::uint8_t m_unknown1F8[0x30];
    int mType;
    std::uint8_t m_unknown22C[0x1];
    std::uint8_t mEnabled;
};

static_assert(offsetof(VehicleAudioState, mSirenMode) == 0x1F4);
static_assert(offsetof(VehicleAudioState, mType) == 0x228);
static_assert(offsetof(VehicleAudioState, mEnabled) == 0x22D);

struct VehicleAudioSnapshot
{
    std::uint8_t m_unknown0[0x2C];
    int mSirenMode;
};

static_assert(offsetof(VehicleAudioSnapshot, mSirenMode) == 0x2C);

struct ActiveVehicleAudioComponent
{
    std::uint8_t m_unknown0[0x8];
    MW05::PhysicsVehicle* mVehicle;
    std::uint8_t m_unknownC[0x8];
    MW05::VehicleAudioState* mState;
};

static_assert(offsetof(ActiveVehicleAudioComponent, mVehicle) == 0x8);
static_assert(offsetof(ActiveVehicleAudioComponent, mState) == 0x14);

struct CARSFX_Context
{
    std::uint8_t m_unknown0[0xC];
    int mOwnerType;
};

static_assert(offsetof(CARSFX_Context, mOwnerType) == 0xC);

struct CARSFX_Component
{
    std::uint8_t m_unknown0[0x4];
    void* mNext;
    std::uint8_t m_unknown8[0x18];
    std::uint32_t mKey;
};

static_assert(offsetof(CARSFX_Component, mNext) == 0x4);
static_assert(offsetof(CARSFX_Component, mKey) == 0x20);

struct AudioVoice
{
    void* mHandle;
    std::uint32_t mPrimaryControl;
    std::int32_t mPitch;
    std::uint32_t mSecondaryControl;
    std::uint32_t mDistanceAttenuation;
    int mSirenMode;
    std::uint32_t mEventId;
    std::uint8_t m_unknown1C[0x4];
    std::uint32_t mReferenceLevel;
    std::uint32_t mAuxiliaryControl;
};

static_assert(offsetof(AudioVoice, mHandle) == 0x0);
static_assert(offsetof(AudioVoice, mPrimaryControl) == 0x4);
static_assert(offsetof(AudioVoice, mPitch) == 0x8);
static_assert(offsetof(AudioVoice, mSecondaryControl) == 0xC);
static_assert(offsetof(AudioVoice, mDistanceAttenuation) == 0x10);
static_assert(offsetof(AudioVoice, mSirenMode) == 0x14);
static_assert(offsetof(AudioVoice, mEventId) == 0x18);
static_assert(offsetof(AudioVoice, mReferenceLevel) == 0x20);
static_assert(offsetof(AudioVoice, mAuxiliaryControl) == 0x24);

struct CARSFX_Siren
{
    std::uint8_t m_unknown0[0x8];
    std::uint8_t mActive;
    std::uint8_t m_unknown9[0x3];
    MW05::SirenMixerControls* mPrimaryMixer;
    MW05::SirenMixerControls* mActiveMixer;
    MW05::CARSFX_Container* mOwner;
    MW05::CARSFX_Container* mActiveOwner;
    std::uint8_t m_unknown1C[0xC];
    MW05::AudioVoice* mVoice;
    float mModeChangeTimer;
    std::uint8_t m_unknown30[0x8];
    int mCachedMode;
    int mPreviousMode;
};

static_assert(offsetof(CARSFX_Siren, mActive) == 0x8);
static_assert(offsetof(CARSFX_Siren, mPrimaryMixer) == 0xC);
static_assert(offsetof(CARSFX_Siren, mActiveMixer) == 0x10);
static_assert(offsetof(CARSFX_Siren, mOwner) == 0x14);
static_assert(offsetof(CARSFX_Siren, mActiveOwner) == 0x18);
static_assert(offsetof(CARSFX_Siren, mVoice) == 0x28);
static_assert(offsetof(CARSFX_Siren, mModeChangeTimer) == 0x2C);
static_assert(offsetof(CARSFX_Siren, mCachedMode) == 0x38);
static_assert(offsetof(CARSFX_Siren, mPreviousMode) == 0x3C);

struct CARSFX_Container
{
    std::uint8_t m_unknown0[0xC];
    MW05::CARSFX_Context* mContext;
    int mChannel;
    int mOwnerType;
    std::uint8_t m_unknown18[0x8];
    MW05::CARSFX_Component* mPrimaryComponents;
    MW05::CARSFX_Component* mActiveComponents;
    std::uint8_t m_unknown28[0x4];
    int mActiveComponentCount;
    int mPrimaryComponentCount;
    MW05::VehicleAudioState* mState;
    std::uint8_t mActive;
    std::uint8_t m_unknown39[0x7];
    float mAudioFrameSeconds;
};

static_assert(offsetof(CARSFX_Container, mContext) == 0xC);
static_assert(offsetof(CARSFX_Container, mChannel) == 0x10);
static_assert(offsetof(CARSFX_Container, mOwnerType) == 0x14);
static_assert(offsetof(CARSFX_Container, mPrimaryComponents) == 0x20);
static_assert(offsetof(CARSFX_Container, mActiveComponents) == 0x24);
static_assert(offsetof(CARSFX_Container, mActiveComponentCount) == 0x2C);
static_assert(offsetof(CARSFX_Container, mPrimaryComponentCount) == 0x30);
static_assert(offsetof(CARSFX_Container, mState) == 0x34);
static_assert(offsetof(CARSFX_Container, mActive) == 0x38);
static_assert(offsetof(CARSFX_Container, mAudioFrameSeconds) == 0x40);
} // namespace NFSMODSDK::MW05::native
