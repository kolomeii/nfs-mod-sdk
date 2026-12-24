#include <NFSMODSDK/Game.UC08/Player/IPlayer.h>
#include <NFSMODSDK/Game.UC08/Vehicle/ISimable.h>
#include <NFSMODSDK/Game.UC08/Vehicle/IVehicle.h>

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <NFSMODSDK/Game.UC08/Pursuit/PolicePursuitAbi.h>
#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>
#include <NFSMODSDK/Game.UC08/World/WorldAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>

#include <algorithm>
#include <cmath>

namespace NFSMODSDK::UC08
{
namespace
{
namespace va = vehicle::address;
namespace vl = vehicle::layout;
namespace wa = world::address;
namespace wl = world::layout;

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
#endif
const NativeFunction<void(__thiscall*)(void*)> DisableDamage{va::DisableDamage};
const NativeFunction<ISimable*(__thiscall*)(IPlayer*)> GetPlayerSimable{va::PlayerGetSimable};
const NativeFunction<int(__thiscall*)(IPlayer*)> GetPlayerPort{va::PlayerGetPort};
const NativeFunction<IVehicle*(__thiscall*)(void*, std::uintptr_t)> QueryVehicle{va::QueryInterface};
const NativeFunction<bool(__thiscall*)(const IVehicle*)> VehicleDestroyed{va::IsDestroyed};
const NativeFunction<unsigned(__thiscall*)(const IVehicle*)> VehicleKey{va::GetVehicleKey};
const NativeFunction<const char*(__thiscall*)(const IVehicle*)> VehicleName{va::GetVehicleName};
const NativeFunction<bool(__thiscall*)(const IVehicle*, unsigned)> GetVehicleLights{va::GetLights};
const NativeFunction<void(__thiscall*)(IVehicle*, unsigned)> EnableVehicleLights{va::EnableLights};
const NativeFunction<void(__thiscall*)(IVehicle*, unsigned)> DisableVehicleLights{va::DisableLights};
using GetSimableOwnerHandle = unsigned(__thiscall*)(const ISimable*);
using GetVehicleSpeed = float(__thiscall*)(const IVehicle*);
using GetVehiclePosition = const Vector3*(__thiscall*)(const IVehicle*);
using GetBodyVector = const Vector3*(__thiscall*)(const void*);
using GetVehicleAI = void*(__thiscall*)(const IVehicle*);
using GetVehicleSimable = ISimable*(__thiscall*)(const IVehicle*);
using GetAIPursuit = void*(__thiscall*)(void*);
const NativeFunction<void*(__thiscall*)(void*, std::uintptr_t)> Query{vehicle::address::QueryInterface};
const NativeFunction<bool(__thiscall*)(const IVehicle*)> VehicleActive{wa::VehicleActive};
const NativeFunction<void(__thiscall*)(void*)> NativeDeactivateAI{wa::DeactivateAI};
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

std::uintptr_t GetMethod(const void* object, std::size_t slot)
{
    const auto table = ReadLiveMemory<const unsigned char*>(object);
    return table ? ReadLiveMemory<std::uintptr_t>(table + slot) : 0;
}
}

bool IVehicle::IsSupported() const
{
    return ReadLiveMemory<std::uintptr_t>(this) == Rebase(GetExecutableBindings().playerVehicle.vehicleVtable);
}

bool IVehicle::IsDestroyed() const
{
    return IsSupported() && BoundFunction(VehicleDestroyed, GetExecutableBindings().playerVehicle.destroyed)(this);
}

void IVehicle::Disable()
{
    auto* damage = IsSupported() ? ReadLiveMemory<void*>(Field<void>(this, vl::VehicleDamage)) : nullptr;
    const auto disable = GetExecutableBindings().playerVehicle.disableDamage;
    if (disable && GetMethod(damage, vl::DisableDamageSlot) == Rebase(disable))
    {
        // IDamageable secondary this. The native operation sets terminal damage
        // and queues EVehicleDestroyed; the ordinary game task observes it.
        BoundFunction(DisableDamage, disable)(damage);
    }
}

unsigned IVehicle::GetVehicleKey() const
{
    // The native model-key method handles the named/runtime collection branch.
    // The adjacent raw collection-key getter can return an instance-specific key.
    return BoundFunction(VehicleKey, GetExecutableBindings().vehicleIdentity.modelKey)(this);
}

const char* IVehicle::GetVehicleName() const
{
    return BoundFunction(VehicleName, GetExecutableBindings().vehicleIdentity.name)(this);
}

bool IVehicle::AreEmergencyLightsOn() const
{
    return BoundFunction(GetVehicleLights, GetExecutableBindings().vehicleLights.get)(this, vehicle::EmergencyLights);
}

void IVehicle::SetEmergencyLights(bool enabled)
{
    const auto& lights = GetExecutableBindings().vehicleLights;
    BoundFunction(enabled ? EnableVehicleLights : DisableVehicleLights,
                  enabled ? lights.enable : lights.disable)(this, vehicle::EmergencyLights);
}

unsigned ISimable::GetOwnerHandle() const
{
    const auto& binding = GetExecutableBindings().vehicleIdentity;
    const auto method = GetLiveVirtualMethod<GetSimableOwnerHandle>(this, binding.ownerHandleSlot);
    return method == NativeFunction<GetSimableOwnerHandle>{binding.ownerHandle}.Get() ? method(this) : 0;
}

IVehicle* ISimable::GetVehicle()
{
    const auto& binding = GetExecutableBindings().playerVehicle;
    auto* owner = ReadLiveMemory<void*>(Field<void*>(this, binding.simableOwner));
    if (!IsReadable(owner, sizeof(void*) * 2))
    {
        return nullptr;
    }
    auto* vehicle = BoundFunction(QueryVehicle, binding.queryInterface)(owner, Rebase(binding.vehicleKey));
    return vehicle && vehicle->IsSupported() ? vehicle : nullptr;
}

IPlayer* IPlayer::GetLocal(int port)
{
    // The native list owns these interfaces. Borrow only for this operation;
    // persistent player state stores identities and observes detach/destruction.
    const auto& binding = GetExecutableBindings().playerVehicle;
    const auto count = ReadLivePreferred<unsigned>(binding.playerCount);
    auto** players = ReadLivePreferred<IPlayer**>(binding.players);
    if (!players || count > vl::MaxLocalPlayers)
    {
        return nullptr;
    }
    for (unsigned i = 0; i < count; ++i)
    {
        auto* player = ReadLiveMemory<IPlayer*>(players + i);
        const auto table = ReadLiveMemory<std::uintptr_t>(player);
        const bool local = std::any_of(binding.playerVtables.begin(), binding.playerVtables.end(),
                                       [table](auto candidate) { return table == Rebase(candidate); });
        // Reuse the table read above until the first native callback. Both
        // method slots are still checked; no object/table is cached across calls.
        const auto* methods = reinterpret_cast<const unsigned char*>(table);
        if (player && local &&
            ReadLiveMemory<std::uintptr_t>(methods + binding.playerPortSlot) == Rebase(binding.getPlayerPort) &&
            ReadLiveMemory<std::uintptr_t>(methods + binding.playerSimableSlot) == Rebase(binding.getPlayerSimable) &&
            BoundFunction(GetPlayerPort, binding.getPlayerPort)(player) == port)
        {
            return player;
        }
    }
    return nullptr;
}

IPlayer* IPlayer::FromListable(void* listable)
{
    return reinterpret_cast<IPlayer*>(static_cast<unsigned char*>(listable) - vl::PlayerListable);
}

ISimable* IPlayer::GetSimable()
{
    const auto& binding = GetExecutableBindings().playerVehicle;
    return GetMethod(this, binding.playerSimableSlot) == Rebase(binding.getPlayerSimable) ?
               BoundFunction(GetPlayerSimable, binding.getPlayerSimable)(this) : nullptr;
}

IVehicle* IPlayer::GetVehicle()
{
    auto* simable = GetSimable();
    return simable ? simable->GetVehicle() : nullptr;
}

bool IVehicle::IsActive() const
{
    return IsSupported() && BoundFunction(VehicleActive, GetExecutableBindings().playerVehicle.active)(this);
}

void IVehicle::DeactivateAI()
{
    const auto getAI = GetVirtualMethod<GetVehicleAI>(this, wl::VehicleAI);
    auto* ai = getAI ? getAI(this) : nullptr;
    if (ai && GetVirtualMethod<decltype(NativeDeactivateAI.Get())>(ai, wl::AIDeactivate) == NativeDeactivateAI.Get())
    {
        // Same operation as encounter cleanup: release the goal, leave the
        // simulation and clear the cop target through its native interface.
        NativeDeactivateAI(ai);
    }
}

bool IVehicle::GetPosition(Vector3& position) const
{
    const auto& binding = GetExecutableBindings().playerVehicle;
    const auto method = GetLiveVirtualMethod<GetVehiclePosition>(this, binding.vehiclePositionSlot);
    const auto* source = method && (!binding.position || method == NativeFunction<GetVehiclePosition>{binding.position}.Get()) ?
                             method(this) : nullptr;
    if (!IsReadable(source, sizeof(*source)))
    {
        return false;
    }
    position = *source;
    return std::isfinite(position.x) && std::isfinite(position.y) && std::isfinite(position.z);
}

bool IVehicle::GetSpeed(float& speed) const
{
    const auto getSpeed = GetLiveVirtualMethod<GetVehicleSpeed>(this, police_pursuit::layout::VehicleSpeed);
    if (!getSpeed) return false;
    const float value = getSpeed(this);
    if (!std::isfinite(value)) return false;
    speed = value;
    return true;
}

bool IVehicle::GetMotion(Vector3& forward, Vector3& velocity) const
{
    if (!IsSupported())
    {
        return false;
    }
    const auto& vehicle = GetExecutableBindings().playerVehicle;
    const auto& motion = GetExecutableBindings().pursuitVisibility;
    auto* simable = GetSimable();
    auto* owner = simable ? ReadLiveMemory<void*>(Field<void>(simable, vehicle.simableOwner)) : nullptr;
    if (!IsReadable(owner, sizeof(void*) * 2) || !vehicle.queryInterface || !motion.rigidBodyKey)
    {
        return false;
    }
    auto* body = BoundFunction(Query, vehicle.queryInterface)(owner, Rebase(motion.rigidBodyKey));
    const auto getForward = GetLiveVirtualMethod<GetBodyVector>(body, motion.bodyForward);
    const auto getVelocity = GetLiveVirtualMethod<GetBodyVector>(body, motion.bodyVelocity);
    const auto* direction = getForward ? getForward(body) : nullptr;
    if (!direction)
    {
        return false;
    }
    forward = *direction;
    const auto* linear = getVelocity ? getVelocity(body) : nullptr;
    if (!linear)
    {
        return false;
    }
    velocity = *linear;
    return std::isfinite(forward.x) && std::isfinite(forward.y) && std::isfinite(forward.z) &&
           std::isfinite(velocity.x) && std::isfinite(velocity.y) && std::isfinite(velocity.z);
}

bool IVehicle::HasPursuit() const
{
    const auto getAI = GetLiveVirtualMethod<GetVehicleAI>(this, wl::VehicleAI);
    auto* ai = getAI ? getAI(this) : nullptr;
    const auto getPursuit = GetLiveVirtualMethod<GetAIPursuit>(ai, wl::AIPursuit);
    return getPursuit && getPursuit(ai);
}

ISimable* IVehicle::GetSimable() const
{
    const auto& binding = GetExecutableBindings().playerVehicle;
    const auto method = GetLiveVirtualMethod<GetVehicleSimable>(this, binding.vehicleSimableSlot);
    return method && (!binding.getVehicleSimable ||
        method == NativeFunction<GetVehicleSimable>{binding.getVehicleSimable}.Get()) ? method(this) : nullptr;
}

bool IVehicle::IsRacer() const
{
    const auto& binding = GetExecutableBindings();
    auto* simable = GetSimable();
    if (!simable)
    {
        return false;
    }
    auto* owner = ReadLiveMemory<void*>(Field<void>(simable, binding.playerVehicle.simableOwner));
    if (!IsReadable(owner, sizeof(void*) * 2))
    {
        return false;
    }
    // Encounter spawning and the racecar constructor install the native goal.
    // IRacer::Start is a race-event operation: it dereferences RaceManager even
    // after its null branch and must never be used to activate ambient racers.
    return BoundFunction(Query, binding.playerVehicle.queryInterface)(
               owner, Rebase(binding.vehicleIdentity.racerInterfaceKey)) != nullptr;
}
}
