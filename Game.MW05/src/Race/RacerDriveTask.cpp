#include <NFSMODSDK/Game.MW05/Race/RacerDriveTask.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
bool RacerDriveTask::IsValid() const
{
    return GameMemory::IsReadable(m_task, MW05::layout::RacerDriveTaskReadableSize);
}

native::IVehicle* RacerDriveTask::GetVehicle() const
{
    // 0x418DF0 stores the vehicle interface at task +0x3C.
    return IsValid() ? MW05::GetField<native::IVehicle*>(m_task, MW05::layout::RacerDriveTaskVehicle) : nullptr;
}

IRigidBody RacerDriveTask::GetRigidBody() const
{
    // 0x42EEAC stores the result of Simable::GetRigidBody at task +0x48.
    return IRigidBody(
        IsValid() ? MW05::GetField<native::IRigidBody*>(m_task, MW05::layout::RacerDriveTaskRigidBody) : nullptr
    );
}

void RacerDriveTask::Update(float dt) const
{
    using UpdateFn = void(NFSMOD_THISCALL*)(void*, float);
    GameMemory::GetRebasedFunction<UpdateFn>(MW05::address::function::RacerDriveTaskUpdate)(m_task, dt);
}
} // namespace NFSMODSDK::MW05
