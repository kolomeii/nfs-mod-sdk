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

## Use from a mod

```cmake
set(NFSMODSDK_GAMES MW05)
add_subdirectory(external/NFSMODSDK)
target_link_libraries(MyMod PRIVATE NFSMODSDK::MW05)
```

Call `GameMemory::Initialize(module, MW05::address::PreferredImageBase)` before any rebasing.

The SDK has no logger or profiler: `Core/Diagnostics.h` lets a mod connect its own during startup.

## Check

```sh
cmake --preset mingw-release
cmake --build --preset mingw-release
```

The `*_HeaderCheck` targets compile every header in its own translation unit.
