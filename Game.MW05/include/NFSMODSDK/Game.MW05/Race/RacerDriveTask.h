#pragma once

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Physics/RigidBody.h>

namespace NFSMODSDK::MW05
{
// Local name for the task consumed by RacerDriveTaskUpdate. The complete
// native class identity/layout is not claimed. Use only during its callback.
class RacerDriveTask final
{
public:
    explicit RacerDriveTask(void* task) :
        m_task(task)
    {
    }

    bool IsValid() const;
    native::IVehicle* GetVehicle() const;
    IRigidBody GetRigidBody() const;
    void Update(float dt) const;

private:
    void* m_task = nullptr;
};
} // namespace NFSMODSDK::MW05
