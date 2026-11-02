#include <NFSMODSDK/Game.MW05/Race/RacerTireDamageAbi.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleAbi.h>
#include <NFSMODSDK/Game.MW05/AI/AICatalog.h>
#include <NFSMODSDK/Game.MW05/AI/AIAbi.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Vehicle.h>

#include <cstddef>
#include <NFSMODSDK/Game.MW05/Constants.h>

#include <cmath>
#include <cstring>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
namespace
{
constexpr int AsciiLowercaseBit = 0x20;
constexpr float MinimumHeadingLengthSquared = 0.0001f;
} // namespace


namespace
{
using GetInterfaceHandleFn = void*(NFSMOD_CDECL*)();
using FindInterfaceFn = void*(NFSMOD_THISCALL*)(void*, void*);
} // namespace

ISimable::ISimable(NativeType* pNativeSimable) :
    m_pNativeSimable(pNativeSimable)
{
}

ISimable ISimable::GetPlayer()
{
    using GetPlayerFn = NativeType*(NFSMOD_CDECL*)(int);
    const auto getPlayer = reinterpret_cast<GetPlayerFn>(GameMemory::Rebase(
        MW05::address::function::GetPlayerGameElement
    ));
    return ISimable(getPlayer ? getPlayer(0) : nullptr);
}

bool ISimable::IsValid() const
{
    return GameMemory::IsReadable(m_pNativeSimable, MW05::layout::ComObjectSize);
}

ISimable::NativeType* ISimable::GetNativeObject() const
{
    return IsValid() ? m_pNativeSimable : nullptr;
}

IVehicle ISimable::GetVehicle() const
{
    auto* simable = GetNativeObject();
    if (!GameMemory::IsReadable(simable, MW05::layout::ComObjectSize))
    {
        return {};
    }
    void* comObject = *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(simable) + sizeof(void*));
    if (!GameMemory::IsReadable(comObject))
    {
        return {};
    }
    const auto getHandle = reinterpret_cast<GetInterfaceHandleFn>(GameMemory::Rebase(
        MW05::address::function::GetVehicleInterfaceHandle
    ));
    const auto findInterface = reinterpret_cast<FindInterfaceFn>(GameMemory::Rebase(
        MW05::address::function::FindInterface
    ));
    return IVehicle(static_cast<native::IVehicle*>(findInterface(comObject, getHandle())));
}

std::uint32_t ISimable::GetHandle() const
{
    // Installed EXE 325304a2...: 0x67E8B5 passes ISimable+8 to 0x679720.
    // That constructor increments global 0x92C688 and registers (serial, ISimable).
    // This is a native serial, not an address or an invented salt layout.
    return GameMemory::IsReadable(m_pNativeSimable, MW05::layout::SimableHandleExtent)
               ? MW05::GetField<const std::uint32_t>(m_pNativeSimable, MW05::layout::SimableHandle)
               : 0;
}

bool ISimable::RequestDespawn() const
{
    using KillFn = void(NFSMOD_THISCALL*)(native::ISimable*);
    const auto kill = GameMemory::GetVirtualFunction<KillFn>(m_pNativeSimable, MW05::slot::SimableKill);
    const auto address = GameMemory::Rebase(MW05::address::function::SimableKill);

    const auto* code = reinterpret_cast<const void*>(address);
    if (reinterpret_cast<std::uintptr_t>(kill) != address || !GameMemory::IsExecutableAddress(code) || !
        GameMemory::IsReadable(code, sizeof(MW05::abi::Vehicle::SimableKillSignature)) || std::memcmp(
            code,
            MW05::abi::Vehicle::SimableKillSignature,
            sizeof(MW05::abi::Vehicle::SimableKillSignature)
        ) != 0 || !GameMemory::IsReadable(m_pNativeSimable, MW05::layout::SimableKilledExtent))
    {
        return false;
    }
    // Native Kill marks Simable+0x1C, queues its owner with 0x676540,
    // and unregisters its activities. Destruction is left to the world manager.
    if (!MW05::GetField<std::uint8_t>(m_pNativeSimable, MW05::layout::SimableKilled))
    {
        kill(m_pNativeSimable);
    }
    return true;
}

IVehicleAI::IVehicleAI(native::IVehicleAI* pNativeAI) :
    m_pNativeAI(pNativeAI)
{
}

bool IVehicleAI::IsValid() const
{
    return GameMemory::IsReadable(m_pNativeAI);
}

IVehicleAI::NativeType* IVehicleAI::GetNativeObject() const
{
    return IsValid() ? m_pNativeAI : nullptr;
}

bool IVehicleAI::IsPoliceUnit() const
{
    auto* ai = GetNativeObject();
    if (!GameMemory::IsReadable(ai))
    {
        return false;
    }
    const void* table = *reinterpret_cast<void**>(ai);
    return table == reinterpret_cast<void*>(GameMemory::Rebase(MW05::address::vtable::AiCopCarVehicleInterface)) ||
           table == reinterpret_cast<void*>(GameMemory::Rebase(MW05::address::vtable::AiHelicopter));
}

bool IVehicleAI::IsPoliceCar() const
{
    auto* ai = GetNativeObject();
    return ai && *reinterpret_cast<void**>(ai) == reinterpret_cast<void*>(GameMemory::Rebase(
               MW05::address::vtable::AiCopCarVehicleInterface
           ));
}

bool IVehicleAI::HasGoal(AIGoal goal) const
{
    using Profile = MW05::abi::AI;
    std::uint32_t hash = 0;
    return IsPoliceCar() &&
           GameMemory::MatchesCode(Profile::IsCurrentGoal, Profile::IsCurrentGoalSignature) &&
           GameMemory::IsReadable(m_pNativeAI, Profile::GoalName + sizeof(hash)) &&
           GetHash(goal, hash) &&
           MW05::GetField<std::uint32_t>(m_pNativeAI, Profile::GoalName) == hash;
}

bool IVehicleAI::HasAction(AIAction action) const
{
    using Profile = MW05::abi::AI;
    std::uint32_t hash = 0;
    if (!IsPoliceCar() ||
        !GameMemory::MatchesCode(Profile::IsCurrentAction, Profile::IsCurrentActionSignature) ||
        !GameMemory::IsReadable(m_pNativeAI, Profile::CurrentGoal + sizeof(void*)) ||
        !GetHash(action, hash))
    {
        return false;
    }
    auto* goal = MW05::GetField<void*>(m_pNativeAI, Profile::CurrentGoal);
    if (!GameMemory::IsReadable(goal, Profile::GoalCurrentAction + sizeof(void*)))
    {
        return false;
    }
    auto* current = MW05::GetField<void*>(goal, Profile::GoalCurrentAction);
    return GameMemory::IsReadable(current, Profile::ActionName + sizeof(hash)) &&
           MW05::GetField<std::uint32_t>(current, Profile::ActionName) == hash;
}

bool IVehicleAI::ReadState(AIState& state) const
{
    state = {};
    using Profile = MW05::abi::AI;
    if (!IsPoliceCar() ||
        !GameMemory::MatchesCode(Profile::IsCurrentGoal, Profile::IsCurrentGoalSignature) ||
        !GameMemory::MatchesCode(Profile::IsCurrentAction, Profile::IsCurrentActionSignature) ||
        !GameMemory::IsReadable(m_pNativeAI, Profile::GoalName + sizeof(std::uint32_t)))
    {
        return false;
    }

    // Follow the fields used by native IsCurrentAction. GetActionName returns
    // UCrc32 via a hidden output argument, not a uint32_t in EAX.
    auto* goal = MW05::GetField<void*>(m_pNativeAI, Profile::CurrentGoal);
    state.goalAvailable = true;
    state.hasGoal = goal != nullptr;
    state.goalHash = MW05::GetField<std::uint32_t>(m_pNativeAI, Profile::GoalName);
    if (goal)
    {
        state.goal = FindGoal(state.goalHash);
        if (GameMemory::IsReadable(goal, Profile::GoalCurrentAction + sizeof(void*)))
        {
            auto* action = MW05::GetField<void*>(goal, Profile::GoalCurrentAction);
            state.hasAction = action != nullptr;
            if (!action)
            {
                state.actionAvailable = true;
            }
            else if (GameMemory::IsReadable(action, Profile::ActionName + sizeof(std::uint32_t)))
            {
                state.actionAvailable = true;
                state.actionHash = MW05::GetField<std::uint32_t>(action, Profile::ActionName);
                state.action = FindAction(state.actionHash);
            }
        }
    }
    else
    {
        state.actionAvailable = true;
    }

    const CAITarget target(MW05::GetField<native::AITarget*>(m_pNativeAI, Profile::Target));
    state.targetKind = target.GetKind();
    state.positionAvailable = target.ReadPosition(state.targetPosition);
    if (state.targetKind == AITargetKind::Object)
    {
        state.targetVehicle = ISimable(target.GetSimable()).GetVehicle().GetNativeObject();
    }
    return true;
}

bool IVehicleAI::StartPatrol() const
{
    // Compatibility entry for existing assignment/cleanup callers, which own
    // native pursuit membership independently of the local behavior transition.
    return IsPoliceCar() && GetPursuitAI().StartPatrol() == AICommandResult::Submitted;
}

bool IVehicleAI::EnableSimplePhysics() const
{
    using Profile = MW05::abi::RacerTireDamage;
    if (!m_pNativeAI || !GameMemory::MatchesCode(Profile::EnableSimplePhysics, Profile::EnableSimplePhysicsSignature))
    {
        return false;
    }
    GameMemory::GetRebasedFunction<void(NFSMOD_THISCALL*)(void*)>(Profile::EnableSimplePhysics)(m_pNativeAI);
    return true;
}

bool IVehicleAI::DisableSimplePhysics() const
{
    using Profile = MW05::abi::RacerTireDamage;
    using Call = void(NFSMOD_THISCALL*)(void*);
    const auto call = GameMemory::GetExecutableVirtualFunction<Call>(m_pNativeAI, Profile::DisableSimplePhysicsSlot);
    if (reinterpret_cast<std::uintptr_t>(call) != GameMemory::Rebase(Profile::DisableSimplePhysics) || !
        GameMemory::MatchesCode(Profile::DisableSimplePhysics, Profile::DisableSimplePhysicsSignature))
    {
        return false;
    }
    // Native transition transfers velocity from the simple body to full physics.
    call(m_pNativeAI);
    return true;
}

IPursuitAI IVehicleAI::GetPursuitAI() const
{
    // This interface displacement is recovered for AICopCar only.
    return IPursuitAI(
        IsPoliceCar()
            ? reinterpret_cast<native::IPursuitAI*>(
                reinterpret_cast<std::uint8_t*>(m_pNativeAI) + MW05::layout::AiCopPursuitInterfaceDelta)
            : nullptr
    );
}

IPursuit IVehicleAI::GetPursuit() const
{
    auto* ai = GetNativeObject();
    using Function = native::IPursuit*(NFSMOD_THISCALL*)(native::IVehicleAI*);
    const auto function = GameMemory::GetVirtualFunction<Function>(ai, MW05::slot::VehiclePursuit);
    return IPursuit(function ? function(ai) : nullptr);
}

bool IVehicleAI::ClearPursuitLink(
    bool& changed) const
{
    changed = false;
    if (!GameMemory::IsReadable(m_pNativeAI, MW05::layout::VehicleAiPursuit + sizeof(void*)))
    {
        return false;
    }
    auto& pursuit = MW05::GetField<native::IPursuit*>(m_pNativeAI, MW05::layout::VehicleAiPursuit);
    changed = pursuit != nullptr;
    if (changed)
    {
        pursuit = nullptr;
    }
    return true;
}

void IVehicleAI::ClearPursuitLinkIf(
    native::IPursuit* expected) const
{
    if (GameMemory::IsReadable(m_pNativeAI, MW05::layout::VehicleAiPursuit + sizeof(void*))
        && MW05::GetField<native::IPursuit*>(m_pNativeAI, MW05::layout::VehicleAiPursuit) == expected)
    {
        MW05::GetField<native::IPursuit*>(m_pNativeAI, MW05::layout::VehicleAiPursuit) = nullptr;
    }
}

CAITarget IVehicleAI::GetTarget() const
{
    auto* ai = GetNativeObject();
    using Function = native::AITarget*(NFSMOD_THISCALL*)(native::IVehicleAI*);
    const auto function = GameMemory::GetVirtualFunction<Function>(ai, MW05::slot::LegacyGetTarget);
    return CAITarget(function ? function(ai) : nullptr);
}

IVehicle IVehicleAI::GetVehicle() const
{
    auto* ai = GetNativeObject();
    using Function = native::IVehicle*(NFSMOD_THISCALL*)(native::IVehicleAI*);
    const auto function = GameMemory::GetVirtualFunction<Function>(ai, MW05::slot::AiVehicle);
    return IVehicle(function ? function(ai) : nullptr);
}

IVehicle::IVehicle(NativeType* pNativeVehicle) :
    m_pNativeVehicle(pNativeVehicle)
{
}

IVehicle IVehicle::Find(const ISimable& simable)
{
    return simable.GetVehicle();
}

bool IVehicle::IsValid() const
{
    return GameMemory::IsReadable(m_pNativeVehicle);
}

IVehicle::NativeType* IVehicle::GetNativeObject() const
{
    return IsValid() ? m_pNativeVehicle : nullptr;
}

ISimable IVehicle::GetSimable() const
{
    using Function = native::ISimable*(NFSMOD_THISCALL*)(native::IVehicle*);
    const auto function = GameMemory::GetVirtualFunction<Function>(m_pNativeVehicle, MW05::slot::VehicleGetSimable);
    return ISimable(function ? function(m_pNativeVehicle) : nullptr);
}

const Vector3* IVehicle::GetPosition() const
{
    auto* vehicle = GetNativeObject();
    using Function = const Vector3*(NFSMOD_THISCALL*)(native::IVehicle*);
    const auto function = GameMemory::GetVirtualFunction<Function>(vehicle, MW05::slot::VehiclePosition);
    return function ? function(vehicle) : nullptr;
}

float IVehicle::GetAbsoluteSpeed() const
{
    auto* vehicle = GetNativeObject();
    using Function = float(NFSMOD_THISCALL*)(native::IVehicle*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(vehicle, MW05::slot::VehicleAbsoluteSpeed);
    return function ? std::fabs(function(vehicle)) : 0.0f;
}

bool IVehicle::GetPerformance(VehiclePerformance& performance) const
{
    performance = {};
    auto* vehicle = GetNativeObject();
    using Function = bool(NFSMOD_THISCALL*)(native::IVehicle*, VehiclePerformance*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(vehicle, MW05::slot::VehiclePerformance);
    if (!function || reinterpret_cast<std::uintptr_t>(function) == GameMemory::Rebase(
            MW05::address::function::PureCall
        ))
    {
        return false;
    }
    // The same three-float result is consumed by native opponent generation
    // at 0x61D8F8..0x61D91A. 0x603EB0 clamps its matching window to 0..1.
    static_assert(sizeof(VehiclePerformance) == 3 * sizeof(float));
    VehiclePerformance result{};
    if (!function(vehicle, &result) || !std::isfinite(result.topSpeed) || !std::isfinite(result.handling) || !
        std::isfinite(result.acceleration) || result.topSpeed < 0.0f || result.handling < 0.0f || result.acceleration <
        0.0f)
    {
        return false;
    }
    performance = result;
    return true;
}

bool IVehicle::ComputeHeading(Vector3& heading) const
{
    return ComputeHeading(&heading);
}

const char* IVehicle::GetVehicleName() const
{
    auto* vehicle = GetNativeObject();
    using Function = const char*(NFSMOD_THISCALL*)(native::IVehicle*);
    const auto function = GameMemory::GetVirtualFunction<Function>(vehicle, MW05::slot::VehicleName);
    return function ? function(vehicle) : nullptr;
}

const char* IVehicle::GetDisplayName(FindTextFunction findText) const
{
    const char* name = GetVehicleName();
    if (!name || !*name)
    {
        return nullptr;
    }

    // Labels.bin uses manufacturer/model keys, not IVehicle's type name.
    // Keep the displayed text in the language resource (also used by car mods).
    static constexpr struct
    {
        const char* type;
        const char* key;
    } names[] = {
        {"DB9", "ASTONMARTIN_DB9"},
        {"A3", "AUDI_A3_20T"},
        {"A4", "AUDI_A4_32"},
        {"TT", "AUDI_TT"},
        {"BMWM3", "BMW_M3_CSL"},
        {"BMWM3GTR", "BMW_M3_GTR"},
        {"BMWM3GTRE46", "BMW_M3_GTRE46"},
        {"CTS", "CADILLAC_CTS"},
        {"CAMARO", "CHEVROLET_CAMARO"},
        {"COBALTSS", "CHEVROLET_COBALTSS"},
        {"CORVETTE", "CORVETTE_CORVETTE_CAR"},
        {"CORVETTEC6R", "CORVETTE_CORVETTEC6R"},
        {"VIPER", "DODGE_VIPER"},
        {"PUNTO", "FIAT_PUNTO"},
        {"FORDGT", "FORD_FORDGT"},
        {"MUSTANGGT", "FORD_MUSTANGGT"},
        {"GALLARDO", "LAMBORGHINI_GALLARDO"},
        {"MURCIELAGO", "LAMBORGHINI_MURCIELAGO"},
        {"IS300", "LEXUS_IS300"},
        {"ELISE", "LOTUS_ELISE"},
        {"RX7", "MAZDA_RX7"},
        {"RX8", "MAZDA_RX8"},
        {"RX8SPEEDT", "MAZDA_RX8SPEED"},
        {"SLR", "MCLAREN_SLR"},
        {"CLK500", "MERCEDES_CLK500"},
        {"SL500", "MERCEDES_SL500"},
        {"SL65", "MERCEDES_SL65"},
        {"ECLIPSEGT", "MITSUBISHI_ECLIPSEGT"},
        {"LANCEREVO8", "MITSUBISHI_LANCEREVO8"},
        {"GTO", "PONTIAC_GTO"},
        {"911GT2", "PORSCHE_911GT2"},
        {"911TURBO", "PORSCHE_911TURBO"},
        {"997S", "PORSCHE_997S"},
        {"CARRERAGT", "PORSCHE_CARRERA_GT"},
        {"CAYMANS", "PORSCHE_CAYMANS"},
        {"CLIO", "RENAULT_CLIO"},
        {"IMPREZAWRX", "SUBARU_IMPREZZAWRX"},
        {"SUPRA", "TOYOTA_SUPRA"},
        {"MONARO", "VAUXHALL_MONARO"},
        {"GTI", "VOLKSWAGEN_GTI"},
    };
    static constexpr std::size_t kKeyCapacity = 96;
    char key[kKeyCapacity]{};
    for (const auto& entry : names)
    {
        if (lstrcmpiA(name, entry.type) == 0)
        {
            lstrcpyA(key, "CARNAME_");
            lstrcatA(key, entry.key);
            break;
        }
    }
    if (!key[0])
    {
        // Alternate key used by the stock frontend at 0x007A9454.
        lstrcpyA(key, "CAR_NAME_");
        lstrcpynA(key + sizeof("CAR_NAME_") - 1, name, sizeof(key) - (sizeof("CAR_NAME_") - 1));
    }
    std::uint32_t hash = MW05::string_hash::InitialValue;
    for (const char* p = key; *p; ++p)
    {
        unsigned char c = static_cast<unsigned char>(*p);
        if (c >= 'a' && c <= 'z')
        {
            c -= 'a' - 'A';
        }
        hash = hash * MW05::string_hash::Multiplier + c;
    }

    const char* localized = findText ? findText(hash) : nullptr;
    return localized ? localized : name;
}

bool IVehicle::IsPoliceName(const char* szVehicleName)
{
    if (!szVehicleName)
    {
        return false;
    }
    for (; szVehicleName[0] && szVehicleName[1] && szVehicleName[2]; ++szVehicleName)
    {
        const char a = static_cast<char>(szVehicleName[0] & ~AsciiLowercaseBit);
        const char b = static_cast<char>(szVehicleName[1] & ~AsciiLowercaseBit);
        const char c = static_cast<char>(szVehicleName[2] & ~AsciiLowercaseBit);
        if (a == 'C' && b == 'O' && c == 'P')
        {
            return true;
        }
    }
    return false;
}

bool IVehicle::ComputeHeading(Vector3* heading) const
{
    auto* vehicle = GetNativeObject();
    if (!heading)
    {
        return false;
    }
    using Function = void(NFSMOD_THISCALL*)(native::IVehicle*, Vector3*);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(vehicle, MW05::slot::VehicleComputeHeading);
    if (!function)
    {
        return false;
    }

    *heading = Vector3{};
    function(vehicle, heading);
    const float horizontalLengthSquared = heading->x * heading->x + heading->z * heading->z;
    if (horizontalLengthSquared < MinimumHeadingLengthSquared)
    {
        return false;
    }
    const float inverseLength = 1.0f / std::sqrt(horizontalLengthSquared);
    heading->x *= inverseLength;
    heading->y = 0.0f;
    heading->z *= inverseLength;
    return true;
}

bool IVehicle::IsPoliceVehicle() const
{
    return IsPoliceName(GetVehicleName());
}

bool IVehicle::IsDestroyed() const
{
    auto* vehicle = GetNativeObject();
    using Function = bool(NFSMOD_THISCALL*)(native::IVehicle*);
    const auto function = GameMemory::GetVirtualFunction<Function>(vehicle, MW05::slot::VehicleDestroyed);
    return !function || function(vehicle);
}

bool IVehicle::IsActive() const
{
    auto* vehicle = GetNativeObject();
    using Function = bool(NFSMOD_THISCALL*)(native::IVehicle*);
    const auto function = GameMemory::GetVirtualFunction<Function>(vehicle, MW05::slot::VehicleActive);
    return function && function(vehicle);
}

bool IVehicle::IsRacer() const
{
    const auto query = GameMemory::GetVirtualFunction<int(NFSMOD_THISCALL*)(void*)>(
        m_pNativeVehicle,
        MW05::slot::VehicleDriverClass
    );
    return query && query(m_pNativeVehicle) == MW05::vehicle_parameter::RacerDriverClass;
}

bool IVehicle::IsStoppedOrUnavailable() const
{
    const auto query = GameMemory::GetVirtualFunction<std::uint8_t(NFSMOD_THISCALL*)(void*)>(
        m_pNativeVehicle,
        MW05::slot::VehicleVisible
    );
    return !query || query(m_pNativeVehicle) != 0;
}

IVehicleAI IVehicle::GetAIVehiclePtr() const
{
    auto* vehicle = GetNativeObject();
    using Function = native::IVehicleAI*(NFSMOD_THISCALL*)(native::IVehicle*);
    const auto function = GameMemory::GetVirtualFunction<Function>(vehicle, MW05::slot::VehicleAi);
    // A readable PlayerCar can already be in base-interface destruction:
    // live menu-exit crash: vtable=0x00890970, slot 43=0x007C5200 (_purecall).
    // Executability alone does not make that method callable. Report no AI so
    // pursuit synchronization stops before touching the outgoing native object.
    const auto address = reinterpret_cast<std::uintptr_t>(function);
    if (!function || address == GameMemory::Rebase(MW05::address::function::PureCall) || !
        GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(function)))
    {
        return {};
    }
    return IVehicleAI(function(vehicle));
}

native::IPerpetrator* IVehicle::GetPerpetrator() const
{
    return static_cast<native::IPerpetrator*>(FindInterface(MW05::address::function::GetPerpetratorInterfaceHandle));
}

void* IVehicle::FindInterface(std::uintptr_t handleFunction) const
{
    auto* vehicle = GetNativeObject();
    if (!GameMemory::IsReadable(vehicle))
    {
        return nullptr;
    }
    using GetSimableFn = native::ISimable*(NFSMOD_THISCALL*)(native::IVehicle*);
    const auto getSimable = GameMemory::GetVirtualFunction<GetSimableFn>(vehicle, MW05::slot::VehicleGetSimable);
    native::ISimable* simable = getSimable ? getSimable(vehicle) : nullptr;
    if (!GameMemory::IsReadable(simable, MW05::layout::ComObjectSize))
    {
        return nullptr;
    }
    void* comObject = *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(simable) + sizeof(void*));
    if (!GameMemory::IsReadable(comObject))
    {
        return nullptr;
    }
    const auto getHandle = reinterpret_cast<GetInterfaceHandleFn>(GameMemory::Rebase(handleFunction));
    const auto findInterface = reinterpret_cast<FindInterfaceFn>(GameMemory::Rebase(
        MW05::address::function::FindInterface
    ));
    return getHandle && findInterface ? findInterface(comObject, getHandle()) : nullptr;
}

bool IVehicle::SetGlare(std::uint32_t light, bool enabled) const
{
    auto* vehicle = GetNativeObject();
    using Function = void(NFSMOD_THISCALL*)(native::IVehicle*, std::uint32_t);
    const auto function = GameMemory::GetVirtualFunction<Function>(
        vehicle,
        enabled ? MW05::slot::VehicleGlareOn : MW05::slot::VehicleGlareOff
    );
    // Returning from the career menu can leave the previous light owner in
    // IVehicle base destruction (vtable 0x890970). Its glare slots point to
    // _purecall even though both the object and function memory are readable.
    const auto address = reinterpret_cast<std::uintptr_t>(function);
    if (!function || address == GameMemory::Rebase(MW05::address::function::PureCall) || !
        GameMemory::IsExecutableAddress(reinterpret_cast<void*>(function)))
    {
        return false;
    }
    function(vehicle, light);
    return true;
}

bool IVehicle::SetPoliceLightChannels(std::uint32_t channels, bool enabled) const
{
    channels &= MW05::vehicle_light::PoliceAll;
    if (channels == 0u)
    {
        return true;
    }

    // Stock cop paths submit the combined mask in one virtual call. This is
    // significant for renderers that observe the glare transition atomically.
    return SetGlare(channels, enabled);
}

void IVehicle::SetPoliceLights(bool enabled) const
{
    SetPoliceLightChannels(MW05::vehicle_light::PoliceAll, enabled);
}

bool IVehicle::ForceStopOn() const
{
    return ForceStopOn(MW05::vehicle_stop::ForceStop);
}

bool IVehicle::ForceStopOn(std::uint32_t stopType) const
{
    auto* vehicle = GetNativeObject();
    if (!GameMemory::IsReadable(vehicle))
    {
        return false;
    }

    using Function = void(NFSMOD_THISCALL*)(native::IVehicle*, std::uint32_t);
    const auto function = GameMemory::GetExecutableVirtualFunction<Function>(vehicle, MW05::slot::VehicleForceStopOn);
    if (!function)
    {
        return false;
    }

    // Stock AI-racer arrest reaches this slot through speed.exe:0x005E9240.
    // The caller chooses native ForceStopType flags. InputPlayer consumes
    // InstantStop; these flags alone do not immobilize an AI driving task.
    function(vehicle, stopType);
    return true;
}
} // namespace NFSMODSDK::MW05
