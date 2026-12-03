#include <NFSMODSDK/Game.UC08/World/IEncounterMgr.h>

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <NFSMODSDK/Game.UC08/Vehicle/IVehicle.h>
#include <NFSMODSDK/Game.UC08/World/WorldAbi.h>

namespace NFSMODSDK::UC08
{
namespace
{
namespace wa = world::address;
namespace wl = world::layout;
// Native order is name, goal, driver class, vehicle key, position, heading,
// target, immediate. SpawnRequest's constructor swaps the two unsigned fields.
using SpawnMethod = bool(__thiscall*)(IEncounterMgr* manager, const char* name, unsigned goal,
                                     unsigned driverClass, unsigned vehicleKey, const Vector3* position,
                                     const Vector3* heading, ISimable* target, bool immediate);
const NativeFunction<SpawnMethod> Spawn{wa::Spawn};
const NativeFunction<IVehicle*(__thiscall*)(const IEncounterMgr*, unsigned)> NativeFindVehicle{wa::FindVehicle};
const NativeFunction<void*(__thiscall*)(const void*, unsigned)> FindPending{wa::FindPending};
const NativeFunction<bool(__thiscall*)(IEncounterMgr*, unsigned, bool)> Despawn{wa::RequestDespawn};
}

IEncounterMgr* IEncounterMgr::GetInstance()
{
    auto* manager = ReadLivePreferred<IEncounterMgr*>(wa::EncounterManager);
    return ReadLiveMemory<std::uintptr_t>(manager) == Rebase(wa::EncounterInterfaceVtable) ? manager : nullptr;
}

bool IEncounterMgr::TrySpawn(const char* name, unsigned goal, unsigned driverClass, unsigned preset,
                             const Vector3& position, const Vector3& heading, ISimable* target, bool immediate)
{
    return Spawn(this, name, goal, driverClass, preset, &position, &heading, target, immediate);
}

IVehicle* IEncounterMgr::FindVehicle(unsigned name) const
{
    auto* vehicle = NativeFindVehicle(this, name);
    return vehicle && vehicle->IsSupported() ? vehicle : nullptr;
}

bool IEncounterMgr::HasPendingSpawn(unsigned name) const
{
    const auto* primary = reinterpret_cast<const unsigned char*>(this) - wl::EncounterInterface;
    return FindPending(primary, name) != nullptr;
}

bool IEncounterMgr::RequestDespawn(unsigned name, bool requested)
{
    return Despawn(this, name, requested);
}
}
