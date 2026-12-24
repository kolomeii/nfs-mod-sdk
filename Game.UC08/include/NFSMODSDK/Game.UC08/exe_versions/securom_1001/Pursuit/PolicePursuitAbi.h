#pragma once

#include <NFSMODSDK/Game.UC08/Pursuit/PursuitAbi.h>

namespace NFSMODSDK::UC08::police_pursuit
{
namespace address
{
inline constexpr std::uintptr_t PlayerView = 0x01289060; // EVIEW_PLAYER1, not the rear-view mirror.
inline constexpr std::uintptr_t TestViewBounds = 0x0053A900;
inline constexpr std::uintptr_t TestViewBoundsBody = 0x00749F50;
inline constexpr std::uintptr_t CopManager = 0x00DFAB2C;
inline constexpr std::uintptr_t FindOrCreatePursuit = 0x0043E730;
inline constexpr std::uintptr_t ClearPoliceSuppression = 0x00410F80;
inline constexpr std::uintptr_t CanSpawnPolice = 0x00410F20;
inline constexpr std::uintptr_t CanSpawnPoliceSlot = 0x00BDC9E8;
inline constexpr std::uintptr_t CanPursueAIVehicles = 0x0041DB30;
inline constexpr std::uintptr_t CanPursueAIVehiclesSlot = 0x00BDCA04;
inline constexpr std::uintptr_t PatrolAICandidatesCall = 0x00433DF2;
inline constexpr std::uintptr_t PatrolAICandidatesReturn = 0x00433DF4;
inline constexpr std::uintptr_t IsPursuitOver = 0x00432300;
inline constexpr std::uintptr_t TargetConstructor = 0x00416E80;
inline constexpr std::uintptr_t TargetDestructor = 0x00416EF0;
inline constexpr std::uintptr_t TargetSet = 0x00416F10;
inline constexpr std::uintptr_t PerpetratorKey = 0x004022E0;
inline constexpr std::uintptr_t RigidBodyKey = 0x00401AA0;
inline constexpr std::uintptr_t VehicleLists = 0x00DFD154;
inline constexpr std::uintptr_t OtherVehicleList = 0x00DFD3FC;
inline constexpr std::uintptr_t GameTime = 0x007B61D0;
inline constexpr std::uintptr_t SpeedThreshold = 0x00BDBCB8;
inline constexpr std::uintptr_t CopSeenTimerReset = 0x00BDC80C;
inline constexpr std::uintptr_t Trace = 0x0088FF10;
inline constexpr std::uintptr_t InitializeTraceResult = 0x00402AD0;
inline constexpr std::uintptr_t ResolveTraceVehicle = 0x004D19C0;
inline constexpr std::uintptr_t UpdateMeters = 0x00432040;
inline constexpr std::uintptr_t UpdateMetersCall = 0x00454221;
inline constexpr std::uintptr_t SetAIGoal = 0x00425920;
inline constexpr std::uintptr_t RacecarAIVtable = 0x00BDD38C;
inline constexpr std::uintptr_t CopPatrol = 0x0040D570;
inline constexpr std::uintptr_t DetachPursuitMember = 0x00403750;
} // namespace address

namespace layout
{
inline constexpr std::size_t ViewCamera = 0x40;
inline constexpr std::size_t ViewEnabled = 0x0C;
inline constexpr std::size_t ViewProjectionAngle = 0x1E0;
inline constexpr std::size_t CameraPosition = 0x40;
inline constexpr std::size_t TargetStorageSize = 0x44;
inline constexpr std::size_t CopManagerInterface = 0x40;
inline constexpr std::size_t ManagerPendingRoadBlock = 0x78; // Relative to ICopMgr.
inline constexpr std::size_t ManagerSuppressionTime = 0x64;
inline constexpr std::size_t ManagerPoliceEnabled = 0x70;
inline constexpr std::size_t PursuitCopCount = 0x50;
inline constexpr std::size_t PursuitCops = 0x48;
inline constexpr std::size_t PursuitAttachment = 0x24;
inline constexpr std::size_t DetachPursuitMember = 0x0C;
inline constexpr std::size_t CopPatrol = 0x08; // IPursuitAI, secondary +1388.
inline constexpr std::size_t PursuitState = 0x2A8;
inline constexpr std::size_t PursuitHeat = 0xF4;
inline constexpr std::size_t VehicleListCount = 0x08;
inline constexpr unsigned MaximumVehicleListSize = 4096; // Corrupt-list guard.
inline constexpr std::size_t VehicleSpeed = 0xBC;
inline constexpr std::size_t VehicleActive = 0xB4;
inline constexpr std::size_t BodyPosition = 0x20;
inline constexpr std::size_t BodyForward = 0x34;
inline constexpr std::size_t PerpetratorHeat = 0x04;
inline constexpr std::size_t PerpetratorCollisionTime = 0x3C;
inline constexpr std::size_t PursuitTarget = 0xCC;
inline constexpr std::size_t PursuitMeters = 0x2E0;
inline constexpr std::size_t PursuitParameters = 0x110;
inline constexpr std::size_t PursuitUnseenTime = 0x198;
inline constexpr std::size_t PursuitNearestCopUnseenTime = 0x19C;
inline constexpr std::size_t AttribData = 0x04;
inline constexpr std::size_t VisibilityDistance = 0x9C;
inline constexpr std::size_t AIGoal = 0xFC;
inline constexpr std::size_t AISetPursuit = 0xC4;
inline constexpr std::size_t AIGoalObject = 0x11F0;
} // namespace layout

inline constexpr float PatrolRange = 150.0f;
inline constexpr float CloseRange = 50.0f;
inline constexpr float PatrolCone = -0.3f;
inline constexpr float CollisionRecognitionTime = 1.0f;
inline constexpr float PatrolTraceHeight = 0.5f;
inline constexpr float PursuitTraceHeight = 1.5f;
inline constexpr unsigned TraceMask = 3;
inline constexpr unsigned TraceVehicleKind = 3;
inline constexpr std::size_t TraceResultSize = 0x38;
inline constexpr std::size_t TraceResultKind = 0x25;
inline constexpr std::size_t TraceResultObject = 0x34;
inline constexpr unsigned BustedState = 3;
inline constexpr char ArrestGoal[] = "AIGoalStopShort";
inline constexpr std::array<vehicle::EntrySignature, 22> EntrySignatures = {{
    {address::TestViewBounds, {0xE9, 0x4B, 0xF6, 0x20, 0x00}, 5},
    {address::TestViewBoundsBody, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0, 0x8B, 0x45, 0x10}, 9},
    {address::DetachPursuitMember, {0x8B, 0x49, 0x18, 0x85, 0xC9, 0x74, 0x05, 0xE9, 0x44, 0xDD, 0x3B, 0x00}, 12},
    {address::CopPatrol, {0x51, 0x56, 0x8B, 0xF1, 0xE8, 0x27, 0xFC, 0xFF, 0xFF}, 9},
    {address::CanPursueAIVehicles, {0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0x48, 0xAB, 0xDF, 0x00}, 9},
    {address::PatrolAICandidatesCall, {0xFF, 0xD0, 0x84, 0xC0, 0x74, 0x4E}, 6},
    {address::FindOrCreatePursuit, {0x53, 0x8B, 0x5C, 0x24, 0x08, 0x55, 0x56}, 7},
    {address::ClearPoliceSuppression, {0x80, 0x7C, 0x24, 0x04, 0x00, 0x56, 0x8B, 0xF1}, 8},
    {address::CanSpawnPolice, {0x56, 0x8B, 0xF1, 0x8B, 0x06, 0x8B, 0x50, 0x08}, 8},
    {address::IsPursuitOver, {0x8B, 0x81, 0xCC, 0x00, 0x00, 0x00}, 6},
    {address::TargetConstructor, {0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04, 0x89, 0x48, 0x0C}, 9},
    {address::TargetDestructor, {0xC7, 0x01, 0x8C, 0xBA, 0xBD, 0x00}, 6},
    {address::TargetSet, {0xFF, 0x25, 0x80, 0x12, 0xDA, 0x01}, 6},
    {address::Trace, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0}, 6},
    {address::InitializeTraceResult, {0xF3, 0x0F, 0x7E, 0x05, 0xC0, 0xBA, 0xBF, 0x00}, 8},
    {address::ResolveTraceVehicle, {0xFF, 0x25, 0x4C, 0xCE, 0xD9, 0x01}, 6},
    {address::GameTime, {0xD9, 0x05, 0x04, 0xCE, 0x28, 0x01, 0xC3}, 7},
    {address::UpdateMeters, {0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0x48, 0xAB, 0xDF, 0x00}, 9},
    {address::UpdateMetersCall, {0xE8, 0x1A, 0xDE, 0xFD, 0xFF}, 5},
    {address::PerpetratorKey, {0xB8, 0x34, 0xA9, 0xBD, 0x00, 0xC3}, 6},
    {address::RigidBodyKey, {0xB8, 0x24, 0xA8, 0xBD, 0x00, 0xC3}, 6},
    {address::SetAIGoal, {0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x00, 0x12, 0x00, 0x00}, 9},
}};
} // namespace NFSMODSDK::UC08::police_pursuit
