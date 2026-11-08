#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed native rigid-body interface. Its full layout and C++ inheritance
// are unrecovered; this view must never be overlaid on native memory.
class IRigidBody final
{
public:
    explicit IRigidBody(native::IRigidBody* body) :
        m_body(body)
    {
    }

    native::IRigidBody* GetNativeObject() const
    {
        return m_body;
    }

    // Local transaction matching 0x68D014..0x68D03D: validate both setters,
    // then zero angular velocity before linear velocity. Does not set ForceStop.
    bool StopMotion() const;

private:
    native::IRigidBody* m_body = nullptr;
};

// Mask access requires IsWritable(); ClearCache also requires the validated
// collision-filter entrypoints. Resolve again after a world transition.
class WCollider final
{
public:
    explicit WCollider(native::WCollider* object = nullptr) :
        m_object(object)
    {
    }

    bool IsWritable() const;

    native::WCollider* GetNativeObject() const
    {
        return m_object;
    }

    std::uint32_t GetExclusionMask() const;
    void SetExclusionMask(std::uint32_t mask) const;
    void ClearCache() const;

private:
    native::WCollider* m_object;
};

// Primary RigidBody object, distinct from its IRigidBody interface at +48.
// Mask access requires a successful Find() in the current physics callback.
class RigidBody final
{
public:
    explicit RigidBody(native::RigidBody* object = nullptr) :
        m_object(object)
    {
    }

    static RigidBody Find(native::ISimable* simable);

    native::RigidBody* GetNativeObject() const
    {
        return m_object;
    }

    WCollider GetWorldCollider() const;
    std::uint32_t GetExclusionMask() const;
    void SetExclusionMask(std::uint32_t mask) const;

private:
    native::RigidBody* m_object;
};
} // namespace NFSMODSDK::MW05
