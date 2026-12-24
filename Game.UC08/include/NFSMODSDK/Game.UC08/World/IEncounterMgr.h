#pragma once

#include <NFSMODSDK/Core/Vector3.h>

namespace NFSMODSDK::UC08
{
class IVehicle;
class ISimable;

// Borrowed encounter interface on the game thread. Resolve again after callbacks.
class IEncounterMgr
{
public:
    static IEncounterMgr* GetInstance();
    // Requests the native load and placement. True is acceptance, not visibility.
    // Zero position selects automatic placement. The manager copies name and vectors.
    bool TrySpawn(const char* name, unsigned goal, unsigned driverClass, unsigned preset,
                  const Vector3& position, const Vector3& heading,
                  ISimable* target = nullptr, bool immediate = false);
    IVehicle* FindVehicle(unsigned name) const;
    bool HasPendingSpawn(unsigned name) const;
    bool RequestDespawn(unsigned name, bool requested = true);
};
}
