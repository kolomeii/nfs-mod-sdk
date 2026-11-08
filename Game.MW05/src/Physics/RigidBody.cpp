#include <NFSMODSDK/Game.MW05/Physics/RigidBody.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Core/Vector3.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/VirtualSlots.h>

namespace NFSMODSDK::MW05
{
bool IRigidBody::StopMotion() const
{
    void* body = m_body;
    using SetVectorFn = void(NFSMOD_THISCALL*)(void*, const Vector3*);
    const auto setAngular = GameMemory::GetVirtualFunction<SetVectorFn>(body, MW05::slot::RigidBodySetAngularVelocity);
    const auto setLinear = GameMemory::GetVirtualFunction<SetVectorFn>(body, MW05::slot::RigidBodySetLinearVelocity);
    if (!setAngular || !setLinear || !GameMemory::IsExecutableAddress(reinterpret_cast<void*>(setAngular)) || !
        GameMemory::IsExecutableAddress(reinterpret_cast<void*>(setLinear)))
    {
        return false;
    }
    constexpr Vector3 zero{};
    // Native 0x68D014..0x68D03D sets angular velocity before linear velocity.
    setAngular(body, &zero);
    setLinear(body, &zero);
    return true;
}

namespace
{
bool IsWritableObject(void* object, std::size_t size)
{
    MEMORY_BASIC_INFORMATION info{};
    if (!object || !VirtualQuery(object, &info, sizeof(info)) || info.State != MEM_COMMIT || (
            info.Protect & (PAGE_GUARD | PAGE_NOACCESS)))
    {
        return false;
    }
    const auto protection = info.Protect & NFSMODSDK::PageProtectionMask;
    const auto start = reinterpret_cast<std::uintptr_t>(object);
    const auto end = reinterpret_cast<std::uintptr_t>(info.BaseAddress) + info.RegionSize;
    return (protection == PAGE_READWRITE || protection == PAGE_WRITECOPY || protection == PAGE_EXECUTE_READWRITE ||
            protection == PAGE_EXECUTE_WRITECOPY) && start <= end && size <= end - start;
}
} // namespace
bool WCollider::IsWritable() const
{
    return IsWritableObject(m_object, MW05::layout::WorldColliderSize);
}

std::uint32_t WCollider::GetExclusionMask() const
{
    return MW05::GetField<std::uint32_t>(m_object, MW05::layout::WorldColliderExclusionMask);
}

void WCollider::SetExclusionMask(std::uint32_t mask) const
{
    MW05::GetField<std::uint32_t>(m_object, MW05::layout::WorldColliderExclusionMask) = mask;
}

void WCollider::ClearCache() const
{
    using Clear = void(NFSMOD_THISCALL*)(void*);
    GameMemory::GetRebasedFunction<Clear>(MW05::address::function::ClearWorldColliderCache)(m_object);
}

RigidBody RigidBody::Find(native::ISimable* player)
{
    // ISimable::GetRigidBody returns the secondary IRigidBody at RigidBody+48h.
    if (!GameMemory::IsReadable(player, MW05::layout::SimableRigidBody + sizeof(void*)) || GameMemory::GetVirtualFunction<
            void*>(player, MW05::slot::SimableGetRigidBody) != reinterpret_cast<void*>(GameMemory::Rebase(
            MW05::address::function::SimableGetRigidBody
        )))
    {
        return RigidBody{};
    }
    auto* rigid = MW05::GetField<std::uint8_t*>(player, MW05::layout::SimableRigidBody);
    if (reinterpret_cast<std::uintptr_t>(rigid) < MW05::layout::RigidBodyInterface || GameMemory::GetVirtualFunction<void
            *>(rigid, MW05::slot::RigidBodyGetSimable) != reinterpret_cast<void*>(GameMemory::Rebase(
            MW05::address::function::RigidBodyGetSimable
        )))
    {
        return RigidBody{};
    }
    auto* body = reinterpret_cast<native::RigidBody*>(rigid - MW05::layout::RigidBodyInterface);
    if (!IsWritableObject(body, MW05::layout::RigidBodyExclusionMask + sizeof(std::uint32_t)) || MW05::GetField<void*>(
            body,
            MW05::layout::RigidBodySimable
        ) != player)
    {
        return RigidBody{};
    }
    return RigidBody(body);
}

WCollider RigidBody::GetWorldCollider() const
{
    return WCollider(
        m_object ? MW05::GetField<native::WCollider*>(m_object, MW05::layout::RigidBodyWorldCollider) : nullptr
    );
}

std::uint32_t RigidBody::GetExclusionMask() const
{
    return MW05::GetField<std::uint32_t>(m_object, MW05::layout::RigidBodyExclusionMask);
}

void RigidBody::SetExclusionMask(std::uint32_t mask) const
{
    MW05::GetField<std::uint32_t>(m_object, MW05::layout::RigidBodyExclusionMask) = mask;
}
} // namespace NFSMODSDK::MW05
