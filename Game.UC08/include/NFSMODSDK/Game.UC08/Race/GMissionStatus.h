#pragma once

#include <NFSMODSDK/Core/Vector3.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>

namespace NFSMODSDK::UC08
{
// Borrowed active mission on the game thread. Reacquire after native callbacks
// and world changes; this class does not own the native status.
class GMissionStatus final
{
public:
    static GMissionStatus* GetInstance();
    unsigned GetEventKey() const;
    // Authored type; not the frontend's native mission-kind projection.
    RaceType GetEventType() const;
    // Reads a snapshot in game world coordinates without moving the player.
    bool TryGetStartTransform(Vector3& position, Vector3& forward) const;
    // Snapshot of the active constraint's native timer, in seconds.
    bool TryGetTimer(unsigned key, float& elapsed, float& limit) const;
    // Dispatches to the active graph. Reacquire borrowed objects after dispatch.
    void SendScriptMessage(const char* message);
private:
    GMissionStatus() = delete;
    ~GMissionStatus() = delete;
};
}
