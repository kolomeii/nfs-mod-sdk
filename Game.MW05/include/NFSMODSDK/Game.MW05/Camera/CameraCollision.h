#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Physics/RigidBody.h>

namespace NFSMODSDK::MW05
{
// Identity is only known at CorrectCameraCollision's callsite; do not cast
// this object to CameraAI or retain it beyond the camera update.
class CameraCollision final
{
public:
    explicit CameraCollision(native::CameraCollision* object) :
        m_object(object)
    {
    }

    WCollider GetWorldCollider() const;
    // Entry point validated by collision hook installation.
    bool Correct(native::CameraVector* position, native::CameraVector* target) const;

private:
    native::CameraCollision* m_object;
};
} // namespace NFSMODSDK::MW05
