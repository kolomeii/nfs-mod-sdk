#include <NFSMODSDK/Game.UC08/Player/IPlayer.h>
#include <NFSMODSDK/Game.UC08/Vehicle/ISimable.h>
#include <NFSMODSDK/Game.UC08/Vehicle/IVehicle.h>

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <NFSMODSDK/Game.UC08/Player/PlayerCopAdapterAbi.h>
#include <NFSMODSDK/Game.UC08/Pursuit/PolicePursuitAbi.h>
#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>
#include <NFSMODSDK/Game.UC08/World/WorldAbi.h>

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
    return ReadLiveMemory<std::uintptr_t>(this) == Rebase(va::PVehicleVtable);
}

bool IVehicle::IsDestroyed() const
{
    return IsSupported() && VehicleDestroyed(this);
}

void IVehicle::Disable()
{
    auto* damage = IsSupported() ? ReadLiveMemory<void*>(Field<void>(this, vl::VehicleDamage)) : nullptr;
    if (GetMethod(damage, vl::DisableDamageSlot) == Rebase(va::DisableDamage))
    {
        // IDamageable secondary this. The native operation sets terminal damage
        // and queues EVehicleDestroyed; the ordinary game task observes it.
        DisableDamage(damage);
    }
}

unsigned IVehicle::GetVehicleKey() const
{
    // The native model-key method handles the named/runtime collection branch.
    // The adjacent raw collection-key getter can return an instance-specific key.
    return VehicleKey(this);
}

const char* IVehicle::GetVehicleName() const
{
    return VehicleName(this);
}

bool IVehicle::AreEmergencyLightsOn() const
{
    return GetVehicleLights(this, vehicle::EmergencyLights);
}

void IVehicle::SetEmergencyLights(bool enabled)
{
    if (enabled)
    {
        EnableVehicleLights(this, vehicle::EmergencyLights);
    }
    else
    {
        DisableVehicleLights(this, vehicle::EmergencyLights);
    }
}

unsigned ISimable::GetOwnerHandle() const
{
    const auto method = GetLiveVirtualMethod<GetSimableOwnerHandle>(this, vl::SimableOwnerHandle);
    return reinterpret_cast<std::uintptr_t>(method) == Rebase(va::SimableOwnerHandle) ? method(this) : 0;
}

IVehicle* ISimable::GetVehicle()
{
    auto* owner = ReadLiveMemory<void*>(Field<void*>(this, vl::InterfaceOwner));
    if (!owner)
    {
        return nullptr;
    }
    auto* vehicle = QueryVehicle(owner, Rebase(va::VehicleInterfaceKey));
    return vehicle && vehicle->IsSupported() ? vehicle : nullptr;
}

IPlayer* IPlayer::GetLocal(int port)
{
    // The native list owns these interfaces. Borrow only for this operation;
    // persistent player state stores identities and observes detach/destruction.
    const auto count = ReadLivePreferred<unsigned>(va::LocalPlayerCount);
    auto** players = ReadLivePreferred<IPlayer**>(va::LocalPlayers);
    if (!players || count > vl::MaxLocalPlayers)
    {
        return nullptr;
    }
    for (unsigned i = 0; i < count; ++i)
    {
        auto* player = ReadLiveMemory<IPlayer*>(players + i);
        const auto table = ReadLiveMemory<std::uintptr_t>(player);
        const bool local = std::any_of(vehicle::LocalPlayerVtables.begin(), vehicle::LocalPlayerVtables.end(),
                                       [table](auto candidate) { return table == Rebase(candidate); });
        // Reuse the table read above until the first native callback. Both
        // method slots are still checked; no object/table is cached across calls.
        const auto* methods = reinterpret_cast<const unsigned char*>(table);
        if (player && local &&
            ReadLiveMemory<std::uintptr_t>(methods + vl::PlayerGetPortSlot) == Rebase(va::PlayerGetPort) &&
            ReadLiveMemory<std::uintptr_t>(methods + vl::PlayerGetSimableSlot) == Rebase(va::PlayerGetSimable) &&
            GetPlayerPort(player) == port)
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
    return GetMethod(this, vl::PlayerGetSimableSlot) == Rebase(va::PlayerGetSimable) ? GetPlayerSimable(this) : nullptr;
}

IVehicle* IPlayer::GetVehicle()
{
    auto* simable = GetSimable();
    return simable ? simable->GetVehicle() : nullptr;
}

bool IVehicle::IsActive() const
{
    return IsSupported() && VehicleActive(this);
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
    const auto method = GetLiveVirtualMethod<GetVehiclePosition>(this, wl::VehiclePosition);
    const auto* source = method ? method(this) : nullptr;
    if (!source)
    {
        return false;
    }
    position = *source;
    return std::isfinite(position.x) && std::isfinite(position.y) && std::isfinite(position.z);
}

bool IVehicle::GetMotion(Vector3& forward, Vector3& velocity) const
{
    if (!IsSupported())
    {
        return false;
    }
    auto* simable = GetSimable();
    auto* owner = simable ? ReadLiveMemory<void*>(Field<void>(simable, vehicle::layout::InterfaceOwner)) : nullptr;
    auto* body = owner ? Query(owner, Rebase(police_pursuit::address::RigidBodyKey)) : nullptr;
    const auto getForward = GetLiveVirtualMethod<GetBodyVector>(body, player_cop_adapter::layout::BodyForward);
    const auto getVelocity = GetLiveVirtualMethod<GetBodyVector>(body, player_cop_adapter::layout::BodyVelocity);
    const auto* direction = getForward ? getForward(body) : nullptr;
    if (!direction)
    {
        return false;
    }
    forward = *direction;
    const auto* motion = getVelocity ? getVelocity(body) : nullptr;
    if (!motion)
    {
        return false;
    }
    velocity = *motion;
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
    const auto getSimable = GetLiveVirtualMethod<GetVehicleSimable>(this, wl::VehicleSimable);
    return getSimable ? getSimable(this) : nullptr;
}

bool IVehicle::IsRacer() const
{
    auto* simable = GetSimable();
    if (!simable)
    {
        return false;
    }
    auto* owner = ReadLiveMemory<void*>(Field<void>(simable, vehicle::layout::InterfaceOwner));
    if (!owner)
    {
        return false;
    }
    // Encounter spawning and the racecar constructor install the native goal.
    // IRacer::Start is a race-event operation: it dereferences RaceManager even
    // after its null branch and must never be used to activate ambient racers.
    return Query(owner, Rebase(wa::RacerInterfaceKey)) != nullptr;
}
}
