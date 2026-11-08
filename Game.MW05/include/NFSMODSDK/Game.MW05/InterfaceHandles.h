#pragma once

#include <cstdint>

// Handles identifying interfaces in FindInterface and in constructor registration (0x5D7930).
// confirmed: a concrete table in the registered field holds methods already verified by address.
// strong: the abstract table's slot count fits one known interface; nothing else contradicts it.
// behaviour: named from how the game uses it; the slot count alone does not decide the name.
namespace NFSMODSDK::MW05::interface_handle
{
inline constexpr std::uintptr_t IAttachable = 0x00402820u; // behaviour
inline constexpr std::uintptr_t ISimable = 0x00402830u; // confirmed
inline constexpr std::uintptr_t SimIActivity = 0x004028F0u; // confirmed
inline constexpr std::uintptr_t IVehicleAI = 0x00403700u; // confirmed
inline constexpr std::uintptr_t IHumanAI = 0x00403770u; // strong
inline constexpr std::uintptr_t IPerpetrator = 0x004037E0u; // confirmed
inline constexpr std::uintptr_t IRacer = 0x00403850u; // behaviour
inline constexpr std::uintptr_t IPursuit = 0x004038C0u; // confirmed
inline constexpr std::uintptr_t IPursuitAI = 0x004038E0u; // behaviour
inline constexpr std::uintptr_t ICollisionBody = 0x004039C0u; // strong
inline constexpr std::uintptr_t IRBVehicle = 0x004039E0u; // strong
inline constexpr std::uintptr_t IRigidBody = 0x004039F0u; // strong
inline constexpr std::uintptr_t IInput = 0x00403F90u; // strong
inline constexpr std::uintptr_t IEngine = 0x00404020u; // strong
inline constexpr std::uintptr_t ISuspension = 0x00404040u; // strong
inline constexpr std::uintptr_t IAIHelicopter = 0x00404060u; // strong
inline constexpr std::uintptr_t IVehicle = 0x004040E0u; // confirmed
inline constexpr std::uintptr_t IRacerBustState = 0x00405000u; // behaviour
} // namespace NFSMODSDK::MW05::interface_handle
