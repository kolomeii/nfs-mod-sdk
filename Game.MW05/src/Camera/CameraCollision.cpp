#include <NFSMODSDK/Game.MW05/Camera/CameraCollision.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
WCollider CameraCollision::GetWorldCollider() const
{
    return WCollider(
        GameMemory::IsReadable(m_object, MW05::layout::CameraWorldCollider + sizeof(void*))
            ? MW05::GetField<native::WCollider*>(m_object, MW05::layout::CameraWorldCollider)
            : nullptr
    );
}

bool CameraCollision::Correct(native::CameraVector* position, native::CameraVector* target) const
{
    using Correct = bool(NFSMOD_THISCALL*)(native::CameraCollision*, native::CameraVector*, native::CameraVector*);
    return GameMemory::GetRebasedFunction<Correct>(MW05::address::function::CorrectCameraCollision)(
        m_object,
        position,
        target
    );
}
} // namespace NFSMODSDK::MW05
