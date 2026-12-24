#include <NFSMODSDK/Game.UC08/World/IEncounterMgr.h>

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <NFSMODSDK/Game.UC08/Vehicle/IVehicle.h>
#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>

namespace NFSMODSDK::UC08
{
namespace
{
// Native order is name, goal, driver class, vehicle key, position, heading,
// target, immediate. SpawnRequest's constructor swaps the two unsigned fields.
using SpawnMethod = bool(__thiscall*)(IEncounterMgr* manager, const char* name, unsigned goal,
                                     unsigned driverClass, unsigned vehicleKey, const Vector3* position,
                                     const Vector3* heading, ISimable* target, bool immediate);
using FindVehicleMethod = IVehicle*(__thiscall*)(const IEncounterMgr*, unsigned);
using FindPendingMethod = void*(__thiscall*)(const void*, unsigned);
using DespawnMethod = bool(__thiscall*)(IEncounterMgr*, unsigned, bool);
}

IEncounterMgr* IEncounterMgr::GetInstance()
{
    const auto& binding = GetExecutableBindings().encounter;
    auto* manager = ReadLivePreferred<IEncounterMgr*>(binding.manager);
    return ReadLiveMemory<std::uintptr_t>(manager) == Rebase(binding.interfaceVtable) ? manager : nullptr;
}

bool IEncounterMgr::TrySpawn(const char* name, unsigned goal, unsigned driverClass, unsigned preset,
                             const Vector3& position, const Vector3& heading, ISimable* target, bool immediate)
{
    const NativeFunction<SpawnMethod> spawn{GetExecutableBindings().encounter.spawn};
    return spawn(this, name, goal, driverClass, preset, &position, &heading, target, immediate);
}

IVehicle* IEncounterMgr::FindVehicle(unsigned name) const
{
    const auto& binding = GetExecutableBindings().encounter;
    const NativeFunction<FindVehicleMethod> findVehicle{binding.findVehicle};
    auto* vehicle = findVehicle(this, name);
    return ReadLiveMemory<std::uintptr_t>(vehicle) == Rebase(binding.vehicleVtable) ? vehicle : nullptr;
}

bool IEncounterMgr::HasPendingSpawn(unsigned name) const
{
    const auto& binding = GetExecutableBindings().encounter;
    const auto* primary = reinterpret_cast<const unsigned char*>(this) - binding.interfaceOffset;
    const NativeFunction<FindPendingMethod> findPending{binding.findPending};
    return findPending(primary, name) != nullptr;
}

bool IEncounterMgr::RequestDespawn(unsigned name, bool requested)
{
    const NativeFunction<DespawnMethod> despawn{GetExecutableBindings().encounter.requestDespawn};
    return despawn(this, name, requested);
}
}
