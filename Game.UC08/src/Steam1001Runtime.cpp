#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Runtime.h>

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Identity.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/RuntimeAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/VehicleAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/World/WorldAbi.h>

#include <windows.h>

namespace NFSMODSDK::UC08::exe_versions::steam_1001
{
namespace
{
constexpr NativeFunction<void*(__thiscall*)(void*)> GetSimable{vehicle::PlayerGetSimable};
constexpr NativeFunction<void*(__thiscall*)(void*, std::uintptr_t)> QueryInterface{vehicle::QueryInterface};
constexpr NativeFunction<bool(__thiscall*)(const void*)> IsVehicleActive{world::VehicleActive};
constexpr NativeFunction<bool(__thiscall*)(const void*)> IsVehicleDestroyed{vehicle::IsDestroyed};
constexpr NativeFunction<bool(__thiscall*)(const void*, unsigned)> CheckLights{vehicle::GetLights};
constexpr NativeFunction<void(__thiscall*)(void*, unsigned)> EnableLights{vehicle::EnableLights};
constexpr NativeFunction<void(__thiscall*)(void*, unsigned)> DisableLights{vehicle::DisableLights};

void* LocalVehicle()
{
    // Same first-local-player route as the game. Do not retain native objects across frames.
    if (!ReadPreferred<unsigned>(runtime::LocalPlayerCount))
        return nullptr;
    auto* player = ReadMemory<void*>(ReadPreferred<void**>(runtime::LocalPlayers));
    const auto table = ReadMemory<std::uintptr_t>(player);
    bool known = false;
    for (const auto candidate : runtime::LocalPlayerVtables)
        known |= table == Rebase(candidate);
    if (!known || ReadMemory<std::uintptr_t>(reinterpret_cast<const void*>(table + runtime::PlayerGetSimableSlot))
                      != Rebase(vehicle::PlayerGetSimable))
        return nullptr;
    auto* simable = static_cast<unsigned char*>(GetSimable(player));
    auto* owner = simable ? ReadMemory<void*>(simable + runtime::SimableInterfaceOwner) : nullptr;
    if (!IsReadable(owner, sizeof(void*) * 2))
        return nullptr;
    auto* car = QueryInterface(owner, Rebase(vehicle::VehicleInterfaceKey));
    return ReadMemory<std::uintptr_t>(car) == Rebase(vehicle::PVehicleVtable) ? car : nullptr;
}
}

Host IdentifyHost()
{
    static const Host host = []
    {
        // Fingerprint the actual main module, not a file beside the ASI or a guessed filename.
        wchar_t path[32768]{};
        const DWORD length = GetModuleFileNameW(nullptr, path, static_cast<DWORD>(sizeof(path) / sizeof(*path)));
        if (!length || length >= sizeof(path) / sizeof(*path))
            return Host::Other;
        WIN32_FILE_ATTRIBUTE_DATA file{};
        if (!GetFileAttributesExW(path, GetFileExInfoStandard, &file) || file.nFileSizeHigh || file.nFileSizeLow != FileSize)
            return Host::Other;
        return VerifyFileSha256(path, ExecutableSha256) ? Host::Steam1001 : Host::UnsupportedSteam;
    }();
    return host;
}

bool VerifyLightRuntime()
{
    return VerifyExecutable() && Rebase(PreferredBase) == PreferredBase &&
           MatchesBytes(vehicle::PlayerGetSimable, vehicle::PlayerGetSimableBootstrapPrefix) &&
           MatchesBytes(vehicle::PlayerGetPort, vehicle::PlayerGetPortBootstrapPrefix) &&
           MatchesBytes(vehicle::QueryInterface, vehicle::QueryInterfaceBootstrapPrefix) &&
           MatchesBytes(vehicle::VehicleInterfaceKey, vehicle::VehicleInterfaceKeyBootstrapPrefix) &&
           MatchesBytes(world::VehicleActive, world::VehicleActiveBootstrapPrefix) &&
           MatchesBytes(vehicle::IsDestroyed, vehicle::IsDestroyedCode) &&
           MatchesBytes(vehicle::GetSimable, vehicle::GetSimableCode) &&
           MatchesBytes(vehicle::GetPosition, vehicle::GetPositionThunk) &&
           MatchesBytes(vehicle::GetPositionFromSimable, vehicle::GetPositionFromSimablePrefix) &&
           MatchesBytes(vehicle::GetLights, vehicle::GetLightsCode) &&
           MatchesBytes(vehicle::EnableLights, vehicle::EnableLightsCode) &&
           MatchesBytes(vehicle::DisableLights, vehicle::DisableLightsCode) &&
           ReadPreferred<std::uintptr_t>(vehicle::PVehicleVtable + vehicle::GetLightsSlot) == Rebase(vehicle::GetLights) &&
           ReadPreferred<std::uintptr_t>(vehicle::PVehicleVtable + vehicle::EnableLightsSlot) == Rebase(vehicle::EnableLights) &&
           ReadPreferred<std::uintptr_t>(vehicle::PVehicleVtable + vehicle::DisableLightsSlot) == Rebase(vehicle::DisableLights);
}

bool HasActiveLocalVehicle()
{
    auto* car = LocalVehicle();
    return car && IsVehicleActive(car);
}

bool ResetLocalVehicleEmergencyLights()
{
    auto* car = LocalVehicle();
    if (!car || !IsVehicleActive(car))
        return false;
    if (CheckLights(car, runtime::EmergencyLightMask))
        DisableLights(car, runtime::EmergencyLightMask);
    return true;
}

bool LocalVehicleHasEmergencyLights(const void* candidate)
{
    auto* car = candidate ? LocalVehicle() : nullptr;
    return car && car == candidate && IsVehicleActive(car) && !IsVehicleDestroyed(car) &&
           CheckLights(car, runtime::EmergencyLightMask);
}

bool ToggleLocalVehicleEmergencyLights(bool& enabled)
{
    auto* car = LocalVehicle();
    if (!car || !IsVehicleActive(car) || IsVehicleDestroyed(car))
        return false;
    if (CheckLights(car, runtime::EmergencyLightMask))
        DisableLights(car, runtime::EmergencyLightMask);
    else
        EnableLights(car, runtime::EmergencyLightMask);
    enabled = CheckLights(car, runtime::EmergencyLightMask);
    return true;
}
}
