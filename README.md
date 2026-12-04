# NFSMODSDK

Native contracts for Need for Speed mods: Windows x86, C++17, MinGW or MSVC-compatible conventions.

| Path | Namespace | Contents |
| --- | --- | --- |
| `Core/` | `NFSMODSDK` | Process memory, rebasing, patches and detours, calling conventions; no game knowledge |
| `Game.MW05/` | `NFSMODSDK::MW05` | Most Wanted 2005, `speed.exe` SHA256 `325304a2...56a968` |
| `Game.UC08/` | `NFSMODSDK::UC08` | Undercover 2008, `nfs.exe` SHA256 `6caed72e...af95b4` |

Each game has its own `include/` root and target, so a game can include only `Core` and itself.
There is no shared game model: the same name in two games does not mean the same contract, and
addresses or layouts are never copied between games. A new game starts from its own executable
fingerprint and disassembly evidence.

## Conventions

Every game and every mod follows the same split, so code moves between them without translation.

**Where code belongs**

Code is divided by area of responsibility, never by technical kind. SDK areas match the mods' domains: `Action AI Audio Camera Career Frontend Hud Input Physics Player Pursuit Race Resource Vehicle Weapon World`.

| Place | Holds | Must not contain |
| --- | --- | --- |
| `Core/` | Process memory, patches, calling conventions | Game knowledge |
| `Game.<ID>/` root | Profile of one executable: addresses, layouts, slots, signatures, forward declarations | Calls, rules |
| `Game.<ID>/<Area>/<Name>.h`, `src/<Area>/` | Native classes and operations on them, their layouts, identifiers and enums | Mod rules, globals of a mod |
| `Game.<ID>/<Area>/<Name>Abi.h` | Addresses, offsets and signatures of that area | Calls, rules |
| Mod `src/<domain>/` | Rules, state, hooks; anything reaching the mod's `g_pGame` | Addresses, layouts |
| Mod `src/game/` | Composition, settings, startup order | Domain rules |
| Mod `src/platform/` | Mod mechanisms and `sdk.hpp`, the only binding to the SDK | Native contracts |

A file moves to the SDK when its whole include closure is free of the mod. Dependencies go one way: mod to `Game.<ID>` to `Core`.

**Names**

| Thing | Form | Example |
| --- | --- | --- |
| SDK file | `PascalCase.h`, named after its type or area | `Vehicle/VehicleInstance.h`, `Pursuit/PursuitAbi.h` |
| Mod file | `snake_case.hpp` in a domain directory | `src/pursuit/police_pursuit.hpp` |
| Mod adapter with hooks | `native_<area>`, `install_<area>`, `<area>_hooks` | `src/world/native_world.cpp` |
| Domains | `action ai audio camera career core input physics player pursuit race resource ui vehicle weapon world` | |
| SDK namespace | `NFSMODSDK`, `NFSMODSDK::<ID>`; nested `abi address layout slot profile` | `NFSMODSDK::MW05::abi` |
| Mod namespace | `<mod>` root, `<mod>::nfs` for adapters | `cpa::nfs`, `pc::nfs` |
| Aliases from `sdk.hpp` | global `mw05`, `uc08` for the game namespace; `<mod>::native` for its native types | `native::IVehicle`, `mw05::layout::X` |
| Native class | Its original name, with no suffix | `FEPlayerCarDB`, `IVehicle` |
| Opaque identity behind a wrapper class | Same name in the game's `native` namespace | `NFSMODSDK::MW05::native::IVehicle` |
| Mod class | `C<Name>`; interfaces `I<Name>` | `CPursuitSystem` |
| Methods, functions | `PascalCase` starting with a verb | `GetVehicle`, `IsActive` |
| Calling conventions | `NFSMOD_THISCALL`, `NFSMOD_CDECL`, `NFSMOD_FASTCALL`, `NFSMOD_NATIVE_CALLBACK` | |

## Use from a mod

```cmake
set(NFSMODSDK_GAMES MW05)
add_subdirectory(external/NFSMODSDK)
target_link_libraries(MyMod PRIVATE NFSMODSDK::MW05)
```

Call `GameMemory::Initialize(module, MW05::address::PreferredImageBase)` before any rebasing.

The SDK has no logger or profiler: `Core/Diagnostics.h` lets a mod connect its own during startup.

### Undercover: use the game objects directly

Select `UC08` in `NFSMODSDK_GAMES` and link to `NFSMODSDK::UC08`.
Validate the supported executable profile before invoking native operations.
On the game thread, a mechanic can read the local vehicle without any
Police Career globals:

```cpp
#include <NFSMODSDK/Game.UC08/Player/IPlayer.h>
#include <NFSMODSDK/Game.UC08/Vehicle/IVehicle.h>

bool ReadLocalCarPosition(NFSMODSDK::Vector3& result)
{
    auto* player = NFSMODSDK::UC08::IPlayer::GetLocal();
    auto* vehicle = player ? player->GetVehicle() : nullptr;
    return vehicle && vehicle->IsActive() && vehicle->GetPosition(result);
}
```

| To do this | Include under `Game.UC08/` |
| --- | --- |
| Read authored event key, start transform or active constraint timer | `Race/GMissionStatus.h` |
| Check whether the game's loading barrier is still open | `Race/GGameStatus.h` |
| Request native placement of a local player | `World/LocalPlayerPlacement.h` |
| Request a native encounter, then find or retire its vehicle | `World/IEncounterMgr.h` |
| Read device state or edit native bindings | `Input/GameDevice.h` |

These are borrowed game-owned interfaces. After a callback that can replace
the mission, player or world, resolve the object again. A successful spawn
request means it was accepted, not that the vehicle is loaded. The game
profile owns addresses and signatures; the mod owns timing, fallback policy,
custom content IDs and which hooks it installs.

### Undercover: read-only police speech reference

[Police speech reference](Game.UC08/docs/police-speech-reference.md) lists all 242 stock event descriptors and the RU/EN sample banks. Include `Audio/PoliceSpeechCatalog.h` to look up an event for an existing playback system. The catalog does not play audio or modify game state.

## Check

```sh
cmake --preset mingw-release
cmake --build --preset mingw-release
```

The `*_HeaderCheck` targets compile every header in its own translation unit.
