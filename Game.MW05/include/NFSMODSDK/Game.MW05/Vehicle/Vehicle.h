#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehiclePerformance.h>

#include <NFSMODSDK/Game.MW05/Pursuit/PursuitAI.h>
#include <NFSMODSDK/Game.MW05/AI/AIState.h>

#include <cstdint>

#include <NFSMODSDK/Game.MW05/Pursuit/Pursuit.h>
#include <NFSMODSDK/Core/Vector3.h>

namespace NFSMODSDK::MW05
{
class IVehicle;
class ISimable;

// MW05 performance ratings used by native opponent matching (0..1).
using MW05::VehiclePerformance;

// Borrowed native::ISimable interface, not the primary Simable object.
class ISimable final
{
public:
    using NativeType = native::ISimable;
    ISimable() = default;
    explicit ISimable(NativeType* pNativeSimable);

    static ISimable GetPlayer();

    bool IsValid() const;
    NativeType* GetNativeObject() const;
    IVehicle GetVehicle() const;
    std::uint32_t GetHandle() const;
    bool RequestDespawn() const;

private:
    NativeType* m_pNativeSimable = nullptr;
};

// Borrowed native::IVehicleAI returned by IVehicle::GetAIVehiclePtr.
class IVehicleAI final
{
public:
    using NativeType = native::IVehicleAI;
    IVehicleAI() = default;
    explicit IVehicleAI(native::IVehicleAI* pNativeAI);

    bool IsValid() const;
    NativeType* GetNativeObject() const;
    bool IsPoliceUnit() const;
    bool IsPoliceCar() const;
    bool HasGoal(AIGoal goal) const;
    bool HasAction(AIAction action) const;
    // Main simulation thread only. False leaves an empty snapshot; individual
    // availability flags distinguish partially readable native state.
    bool ReadState(AIState& state) const;
    bool StartPatrol() const;
    bool EnableSimplePhysics() const;
    bool DisableSimplePhysics() const;
    IPursuitAI GetPursuitAI() const;
    IPursuit GetPursuit() const;
    // Local field operations; these do not detach native pursuit participants.
    bool ClearPursuitLink(bool& changed) const;
    void ClearPursuitLinkIf(native::IPursuit* expected) const;
    CAITarget GetTarget() const;
    IVehicle GetVehicle() const;

private:
    NativeType* m_pNativeAI = nullptr;
};

// Non-owning native IVehicle view. It is safe to copy and never changes game
// ownership. Vehicle-specific virtual calls are named at this boundary.
class IVehicle final
{
public:
    using NativeType = native::IVehicle;
    IVehicle() = default;
    explicit IVehicle(NativeType* pNativeVehicle);

    static IVehicle Find(const ISimable& simable);

    bool IsValid() const;
    NativeType* GetNativeObject() const;
    ISimable GetSimable() const;
    const Vector3* GetPosition() const;
    float GetAbsoluteSpeed() const;
    bool GetPerformance(VehiclePerformance& performance) const;
    bool ComputeHeading(Vector3& heading) const;
    const char* GetVehicleName() const;
    // Native text tables are consulted through findText; null falls back to the vehicle name.
    using FindTextFunction = const char* (*)(std::uint32_t hash);
    const char* GetDisplayName(FindTextFunction findText) const;
    static bool IsPoliceName(const char* name);
    bool ComputeHeading(Vector3* heading) const;
    bool IsPoliceVehicle() const;
    bool IsDestroyed() const;
    bool IsActive() const;
    bool IsRacer() const;
    bool IsStoppedOrUnavailable() const;
    IVehicleAI GetAIVehiclePtr() const;
    native::IPerpetrator* GetPerpetrator() const;
    void* FindInterface(std::uintptr_t nHandleFunction) const;
    bool SetGlare(std::uint32_t nLight, bool bEnabled) const;
    bool SetPoliceLightChannels(std::uint32_t nChannels, bool bEnabled) const;
    void SetPoliceLights(bool bEnabled) const;
    bool ForceStopOn() const;
    bool ForceStopOn(std::uint32_t nStopType) const;

private:
    NativeType* m_pNativeVehicle = nullptr;
};
} // namespace NFSMODSDK::MW05
