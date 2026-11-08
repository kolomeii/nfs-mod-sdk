#pragma once

#include <NFSMODSDK/Core/Vector3.h>

namespace NFSMODSDK::MW05::native
{
// Recovered identities only. Native layout, inheritance and ownership stay opaque.
struct CameraAI;
struct TrackCopCameraMover;
}

namespace NFSMODSDK::MW05
{
// Borrow for the current synchronous operation; resolve again after loading.
class CameraAI final
{
public:
    explicit CameraAI(native::CameraAI* object = nullptr) :
        m_object(object)
    {
    }

    static CameraAI GetPlayer();
    bool IsValid() const;
    bool IsImpactActive() const;
    bool IsTrackCopActive() const;
    // Includes the native cinematic, replay and camera-override gates.
    bool CanBeginImpact() const;
    bool BeginImpact() const;

private:
    native::CameraAI* m_object = nullptr;
};

class TrackCopCameraMover final
{
public:
    explicit TrackCopCameraMover(native::TrackCopCameraMover* object) :
        m_object(object)
    {
    }

    bool FindCopPosition(Vector3* position) const;
    // Conversion used by this mover, not by physics/world collision queries.
    static Vector3 ConvertWorldToCameraPosition(const Vector3& position);

private:
    native::TrackCopCameraMover* m_object;
};

// Partial view of the singleton used by ENISScreenFlash; class layout unknown.
class ScreenEffects final
{
public:
    static ScreenEffects Get();
    bool Flash(float seconds) const;

private:
    void* m_object = nullptr;
};
} // namespace NFSMODSDK::MW05
