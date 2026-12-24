#include <NFSMODSDK/Game.UC08/Race/GGameStatus.h>
#include <NFSMODSDK/Game.UC08/Race/GMissionStatus.h>
#include <NFSMODSDK/Game.UC08/Race/MissionAbi.h>
#include <NFSMODSDK/Game.UC08/World/LocalPlayerPlacement.h>
#include <NFSMODSDK/Game.UC08/NativeClasses.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>

#include <cmath>

namespace NFSMODSDK::UC08
{
namespace
{
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
#endif
using GetPointer = void*(__thiscall*)(const void*);
using GetKey = unsigned(__thiscall*)(const void*);
const NativeFunction<void(__thiscall*)(GMissionStatus*, const char*, unsigned)> Dispatch{mission::address::SendScriptMessage};
const NativeFunction<unsigned(__thiscall*)(const void*)> GetLoadingStatus{mission::address::GetLoadingStatus};
const NativeFunction<bool(__cdecl*)(const Vector3*, const Vector3*, float, unsigned)> PlaceLocalPlayer{
    mission::address::PlaceLocalPlayer};
using GetStartVector = Vector3*(__thiscall*)(const void*, Vector3*);
const NativeFunction<const void*(__cdecl*)(unsigned, unsigned)> FindGameplayElement{
    mission::address::FindGameplayElement};
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
}

GGameStatus* GGameStatus::GetInstance()
{
    const auto& binding = GetExecutableBindings().mission;
    auto* status = ReadPreferred<GGameStatus*>(binding.gameStatus);
    return ReadMemory<std::uintptr_t>(status) == Rebase(binding.gameStatusVtable) ? status : nullptr;
}

bool GGameStatus::IsLoading() const
{
    const auto loadState = BoundFunction(GetLoadingStatus, GetExecutableBindings().mission.loading);
    return loadState(Field<const void>(this, mission::layout::GameStatusLoadingInterface)) != 0;
}

GMissionStatus* GMissionStatus::GetInstance()
{
    const auto& binding = GetExecutableBindings().mission;
    auto* status = ReadPreferred<GMissionStatus*>(binding.status);
    return ReadMemory<std::uintptr_t>(status) == Rebase(binding.statusVtable) ? status : nullptr;
}

unsigned GMissionStatus::GetEventKey() const
{
    const auto getParameters = GetVirtualMethod<GetPointer>(this, mission::layout::StatusParameters);
    auto* parameters = getParameters ? getParameters(this) : nullptr;
    if (ReadMemory<std::uintptr_t>(parameters) != Rebase(GetExecutableBindings().mission.parametersVtable))
    {
        return 0;
    }
    const auto getKey = GetVirtualMethod<GetKey>(parameters, mission::layout::ParametersKey);
    return getKey ? getKey(parameters) : 0;
}

RaceType GMissionStatus::GetEventType() const
{
    const auto key = GetEventKey();
    return key ? Attrib::Gen::gameplay(key).GetEventType() : RaceType::None;
}

bool GMissionStatus::TryGetStartTransform(Vector3& position, Vector3& forward) const
{
    const auto& binding = GetExecutableBindings().mission;
    const auto getParameters = GetVirtualMethod<GetPointer>(this, mission::layout::StatusParameters);
    const auto* parameters = getParameters ? getParameters(this) : nullptr;
    if (ReadMemory<std::uintptr_t>(parameters) != Rebase(binding.parametersVtable))
        return false;
    const auto getPosition = GetVirtualMethod<GetStartVector>(parameters, mission::layout::StartPosition);
    const auto getForward = GetVirtualMethod<GetStartVector>(parameters, mission::layout::StartForward);
    if (reinterpret_cast<std::uintptr_t>(getPosition) != Rebase(binding.startPosition) ||
        reinterpret_cast<std::uintptr_t>(getForward) != Rebase(binding.startForward))
        return false;

    Vector3 p{}, f{};
    getPosition(parameters, &p);
    getForward(parameters, &f);
    const auto finite = [](const Vector3& v) {
        return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
    };
    if (!finite(p) || !finite(f))
        return false;
    position = p;
    forward = f;
    return true;
}

void GMissionStatus::SendScriptMessage(const char* message)
{
    BoundFunction(Dispatch, GetExecutableBindings().mission.send)(this, message, mission::MessageFlags);
}

bool GMissionStatus::TryGetTimer(unsigned key, float& elapsed, float& limit) const
{
    const auto& binding = GetExecutableBindings().mission;
    const auto* constraint = BoundFunction(FindGameplayElement, binding.findElement)(key, mission::ConstraintElementType);
    if (ReadMemory<std::uintptr_t>(constraint) != Rebase(binding.constraintVtable))
    {
        return false;
    }
    const auto* listener = ReadMemory<const void*>(Field<const void>(constraint, mission::layout::ConstraintListener));
    if (ReadMemory<std::uintptr_t>(listener) != Rebase(binding.timerListenerVtable))
    {
        return false; // Not activated yet, or the owning leg has already ended.
    }
    elapsed = ReadMemory<float>(Field<const void>(listener, mission::layout::TimerElapsed));
    limit = ReadMemory<float>(Field<const void>(listener, mission::layout::TimerLimit));
    return std::isfinite(elapsed) && elapsed >= 0 && std::isfinite(limit) && limit > 0;
}

bool IsLocalPlayerPlacementReady()
{
    return ReadPreferred<void*>(GetExecutableBindings().mission.streamingContext) != nullptr;
}

bool TryPlaceLocalPlayer(const Vector3& position, const Vector3& forward, float speed, unsigned localPlayer)
{
    const auto place = BoundFunction(PlaceLocalPlayer, GetExecutableBindings().mission.placement);
    return IsLocalPlayerPlacementReady() && place(&position, &forward, speed, localPlayer);
}
}
