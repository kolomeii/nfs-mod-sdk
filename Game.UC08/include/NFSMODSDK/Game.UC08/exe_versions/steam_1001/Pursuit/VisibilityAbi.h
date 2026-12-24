#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit_visibility
{
inline constexpr std::uintptr_t PlayerView = 0x01275260;
inline constexpr std::uintptr_t PlayerViewName = 0x00C217B8;
inline constexpr std::uintptr_t PlayerViewNameSlot = 0x00D51B3C;
inline constexpr std::size_t ViewEnabled = 0x0C;
inline constexpr std::size_t ViewCamera = 0x40;
inline constexpr std::size_t CameraPosition = 0x40;
inline constexpr std::size_t ProjectionAngle = 0x1E0;
inline constexpr std::uintptr_t TestBounds = 0x0053A7B0;
inline constexpr std::uintptr_t BoundsBody = 0x0074A1D0;
inline constexpr std::uintptr_t PlayerBoundsCall = 0x007785D7;
inline constexpr std::uintptr_t ReadProjectionAngle = 0x0074A2AA;
inline constexpr std::uintptr_t BoundsReturn = 0x0074A701;
inline constexpr std::uintptr_t ReadViewEnabled = 0x0040A0E9;
inline constexpr std::uintptr_t ReadCameraPosition = 0x0040A10E;
inline constexpr std::array<unsigned char, 5> BoundsCode = {0xE9, 0x1B, 0xFA, 0x20, 0x00};
inline constexpr std::array<unsigned char, 9> BoundsBodyPrefix = {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0, 0x8B, 0x45, 0x10};

inline constexpr std::uintptr_t InitializeTrace = 0x00402AA0;
inline constexpr std::uintptr_t Trace = 0x0088FF00;
inline constexpr std::uintptr_t ResolveHit = 0x004D16B0;
inline constexpr std::size_t TraceResultSize = 0x38;
inline constexpr std::size_t TraceResultKind = 0x25;
inline constexpr std::size_t TraceResultObject = 0x34;
inline constexpr std::uintptr_t TraceReturn = 0x00890260;
inline constexpr std::uintptr_t InitializeTraceReturn = 0x00402AF5;
inline constexpr std::uintptr_t ResolveHitReturn = 0x004D16C8;
inline constexpr std::uintptr_t InitializeSightTraceCall = 0x00433B57;
inline constexpr std::uintptr_t SightTraceCall = 0x00433B7B;
inline constexpr std::uintptr_t ResolveSightHitCall = 0x00433B9E;
inline constexpr std::array<unsigned char, 8> InitializeTracePrefix = {0xF3, 0x0F, 0x7E, 0x05, 0xA0, 0xAA, 0xBF, 0x00};
inline constexpr std::array<unsigned char, 6> TracePrefix = {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0};
inline constexpr std::array<unsigned char, 8> ResolveHitPrefix = {0x8B, 0x49, 0x04, 0x68, 0x90, 0x29, 0x40, 0x00};

inline constexpr std::uintptr_t RigidBodyKey = 0x00401A80;
inline constexpr std::uintptr_t RigidBodyName = 0x00BD9824;
inline constexpr std::uintptr_t QueryMinimapBodyCall = 0x005CC1BB;
inline constexpr std::uintptr_t ReadMinimapBodyForward = 0x005CC1C9;
inline constexpr std::size_t BodyPosition = 0x20;
inline constexpr std::size_t BodyVelocity = 0x24;
inline constexpr std::size_t BodyForward = 0x34;
} // namespace NFSMODSDK::UC08::exe_versions::steam_1001::pursuit_visibility
