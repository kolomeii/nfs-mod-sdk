#pragma once

#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableBindings.h>
#include <NFSMODSDK/Game.UC08/Audio/PoliceRadioAbi.h>
#include <NFSMODSDK/Game.UC08/Career/CareerEventAbi.h>
#include <NFSMODSDK/Game.UC08/Frontend/WorldMapAbi.h>
#include <NFSMODSDK/Game.UC08/Resource/AssetLoadingAbi.h>
#include <NFSMODSDK/Game.UC08/Race/MissionAbi.h>
#include <NFSMODSDK/Game.UC08/Player/PlayerCopAdapterAbi.h>
#include <NFSMODSDK/Game.UC08/Pursuit/PolicePursuitAbi.h>
#include <NFSMODSDK/Game.UC08/Pursuit/EquipmentSupportAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/PatrolFeedback.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Pursuit/EquipmentSupportAbi.h>
#include <NFSMODSDK/Game.UC08/Pursuit/HeatAbi.h>
#include <NFSMODSDK/Game.UC08/Pursuit/PursuitAbi.h>
#include <NFSMODSDK/Game.UC08/Pursuit/RadarDetectorAbi.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Audio/PoliceRadioAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Career/CarDatabaseAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Career/CareerEventAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Career/MemcardAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Frontend/CarsAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Frontend/MinimapAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Frontend/WorldMapAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Runtime.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/RuntimeAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Race/MissionAssetsAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Race/MissionAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Pursuit/TargetAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Pursuit/ControllerAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Pursuit/PursuitAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Pursuit/MetersAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Pursuit/VisibilityAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Pursuit/RadarDetectorAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Pursuit/HeatAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Resource/ResourceFileAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/VehicleAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/World/WorldAbi.h>
#include <NFSMODSDK/Game.UC08/World/WorldAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Frontend/PauseAbi.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Resource/CarsVaultAbi.h>
#include <NFSMODSDK/Game.UC08/Resource/AssetLoadingAbi.h>

namespace NFSMODSDK::UC08
{
template<std::size_t Size>
constexpr ExecutableSignature ExecutableBytes(const std::array<unsigned char, Size>& bytes)
{
    return {bytes.data(), Size};
}

inline bool MatchesExecutableSignature(std::uintptr_t entry, ExecutableSignature signature)
{
    const auto* memory = reinterpret_cast<const void*>(Rebase(entry));
    return IsReadable(memory, signature.size) && std::memcmp(memory, signature.bytes, signature.size) == 0;
}

inline const ExecutableBindings& GetExecutableBindings()
{
    namespace db = exe_versions::steam_1001::car_database;
    namespace mem = exe_versions::steam_1001::memcard;
    namespace cars = exe_versions::steam_1001::cars;
    namespace pause = exe_versions::steam_1001::pause;
    namespace vault = exe_versions::steam_1001::cars_vault;
    namespace minimap = exe_versions::steam_1001::minimap;
    namespace map = exe_versions::steam_1001::world_map;
    namespace stockMap = world_map::address;
    namespace encounter = exe_versions::steam_1001::world;
    namespace local = exe_versions::steam_1001::runtime;
    namespace car = exe_versions::steam_1001::vehicle;
    namespace target = exe_versions::steam_1001::pursuit_target;
    namespace heavy = exe_versions::steam_1001::heavy_support;
    namespace stockHeavy = exe_versions::securom_1001::heavy_support;
    namespace gear = exe_versions::steam_1001::equipment;
    namespace pursuit_start = exe_versions::steam_1001::pursuit_controller;
    namespace selection = exe_versions::steam_1001::pursuit;
    namespace meters = exe_versions::steam_1001::pursuit_meters;
    namespace visibility = exe_versions::steam_1001::pursuit_visibility;
    namespace detector = exe_versions::steam_1001::radar_detector;
    namespace offender = exe_versions::steam_1001::heat;
    namespace radio = exe_versions::steam_1001::police_radio;
    namespace gameplay = exe_versions::steam_1001::mission_assets;
    namespace events = exe_versions::steam_1001::mission;
    namespace career = exe_versions::steam_1001::career_event;
    namespace stockCareer = career_event::address;
    namespace resource = exe_versions::steam_1001::resource_file;
    namespace stock = asset_loading;
    static constexpr ExecutableBindings steam = {
        db::UserProfileSingleton, db::SqlDatabaseSingleton, cars::CarsManagerSingleton, pause::TreeNodeVtable,
        cars::DalManagerInstance, db::CarDatabaseOffset,
        db::ReadDatabaseInt, db::WriteDatabaseInt, mem::Load, mem::Defaults, mem::ManagerSingleton, 0, db::HasLoadError,
        mem::Initialize, db::CreatePresetRecord, db::CreateOwnedRecord, db::ConstructPresetRide,
        cars::ConstructFrontend, db::DestroyAttrib, db::FindAttribute,
        cars::ExecuteQuery, cars::GetDalInt, cars::InitializeCars, cars::DestroyCars, cars::SelectCars, cars::SellGarage,
        cars::GarageDialogResult,
        {cars::ExecuteRemoveCustomizableCar, cars::SelectGarageRow, cars::ActivateGarageRow, cars::RefreshGarage,
         cars::SetGarageControls, cars::ProcessFrontendTransitions, pause::BuildMenuTree, cars::DestroyMenuTree,
         cars::InvokeScreenStringMethod, cars::RefreshMenuScreen},
        cars::CarLabel, cars::CarFrontend, cars::FrontendManufacturer,
        cars::ManufacturerLabel, cars::CarUnlock, cars::AppendRow,
        cars::StockQueryVtable, cars::PinkSlipQueryVtable, cars::OwnedQueryVtable,
        ExecutableBytes(db::DatabaseIntPrefix), ExecutableBytes(db::DatabaseIntPrefix), ExecutableBytes(db::CreateOwnedPrefix),
        cars::LanguageTable, cars::FEManagerSingleton, cars::FindScreen, cars::InvokeScreenMethod, cars::SetCarHeat,
        cars::FindLanguageString, cars::RawLanguageLookup, cars::GetLanguageString,
        false, false, false, true,
        {vault::StageRunSlot, vault::StageRun, vault::ReadWholeFile, vault::MountVpak, vault::FreeFileBuffer,
         vault::CarsVault, vault::AllocatorContext, ExecutableBytes(vault::StageRunSignature),
         ExecutableBytes(vault::ReadWholeFilePrefix), ExecutableBytes(vault::MountVpakPrefix),
         ExecutableBytes(vault::FreeFileBufferPrefix)},
        {minimap::UpdatePlayerMarkerCall, minimap::UpdatePlayerMarker, minimap::SetPlayerColorCall,
         minimap::SetObjectColor, minimap::GetFlashColor, minimap::PlayerMarkerOffset,
         ExecutableBytes(minimap::UpdatePlayerPrefix), ExecutableBytes(minimap::SetPlayerColorCallSignature),
         ExecutableBytes(minimap::SetObjectColorPrefix),
         ExecutableBytes(minimap::GetFlashColorPrefix), &exe_versions::steam_1001::LocalVehicleHasEmergencyLights},
        {minimap::UpdatePoliceMarkersCall, minimap::UpdatePoliceMarkers, minimap::AcquireMarker, minimap::PlaceMarker,
         minimap::GetVehicleCoordinates, minimap::SetMarkerTexture, ExecutableBytes(minimap::UpdatePoliceMarkersPrefix),
         ExecutableBytes(minimap::AcquireMarkerPrefix), ExecutableBytes(minimap::PlaceMarkerPrefix),
         ExecutableBytes(minimap::VehicleCoordinatesPrefix), ExecutableBytes(minimap::SetMarkerTexturePrefix)},
        {encounter::EncounterManager, encounter::EncounterInterfaceVtable, encounter::Spawn, encounter::FindVehicle,
         encounter::FindPending, encounter::RequestDespawn, exe_versions::steam_1001::vehicle::PVehicleVtable,
         encounter::EncounterInterfaceOffset, encounter::HashString, ExecutableBytes(encounter::SpawnBootstrapPrefix),
         ExecutableBytes(encounter::FindVehicleBootstrapPrefix), ExecutableBytes(encounter::FindPendingBootstrapPrefix),
         ExecutableBytes(encounter::RequestDespawnBootstrapPrefix), ExecutableBytes(encounter::HashStringBootstrapPrefix)},
        {exe_versions::steam_1001::runtime::EncounterServiceSlot, encounter::EncounterService,
         encounter::EncounterDestroyCall, encounter::EncounterDestroy, encounter::CleanupKeepVehicleCall,
         encounter::KeepVehicle, encounter::ServiceIdentifier, ExecutableBytes(encounter::EncounterServiceBootstrapPrefix),
         ExecutableBytes(encounter::EncounterDestroyPrefix), ExecutableBytes(encounter::KeepVehicleBootstrapPrefix)},
        {radio::FederalVehicleCompare, exe_versions::steam_1001::vehicle::PVehicleVtable,
         exe_versions::steam_1001::vehicle::GetVehicleKey, radio::VehicleKeySlot,
         ExecutableBytes(radio::FederalCollectionRead)},
        {gameplay::BootGameplayCall, gameplay::LoadGameplay, gameplay::GlobalGameplayManager,
         resource::GlobalResourceAllocator, gameplay::FinishRaceTypeRegistrationCall, gameplay::LuaPushString,
         gameplay::LuaPushNumber, gameplay::LuaSetTable, gameplay::LuaSetTop, resource::Request, resource::IsComplete,
         ExecutableBytes(gameplay::LoadGameplaySignature), ExecutableBytes(gameplay::LuaPushStringSignature),
         ExecutableBytes(gameplay::LuaPushNumberSignature), ExecutableBytes(gameplay::LuaSetTableSignature),
         ExecutableBytes(gameplay::LuaSetTopSignature), ExecutableBytes(resource::RequestPrefix),
         ExecutableBytes(resource::IsCompletePrefix)},
        {events::CurrentHub, events::CareerHubVtable, events::StartEventFromKey, events::EventDatabase,
         events::FindEventParameters, events::PlaceLocalPlayer, events::PlacementStreamingContext,
         events::GetStartPosition, events::GetStartForward, events::Status, events::StatusVtable,
         events::ParametersVtable, events::InitializeStatusSlot, events::InitializeStatus, events::SendScriptMessage,
         events::GameStatus, events::GameStatusVtable, events::GetLoadingStatus, events::FindGameplayElement,
         events::ConstraintVtable, events::TimerListenerVtable, events::AwardEventCash, events::AwardEventCashCall,
         events::FindAttribCollection, events::ConstructAttribInstance, ExecutableBytes(events::InitializePrefix),
         ExecutableBytes(events::SendPrefix), ExecutableBytes(events::LoadingPrefix),
         ExecutableBytes(events::PlacementPrefix), ExecutableBytes(events::FindElementPrefix),
         ExecutableBytes(events::StartEventPrefix), ExecutableBytes(events::FindParametersPrefix),
         ExecutableBytes(events::AwardCashPrefix)},
        {career::RefreshAvailable, events::CareerHubVtable + career::RefreshAvailableSlot,
         career::ClearList, career::AppendAvailable, career::FindById, career::FindRaceByKey,
         career::NearbyEvent, career::RaceNowVtable + career::NearbyEventSlot,
         career::EngageEvent, career::RaceNowVtable + career::EngageEventSlot, career::StartCurrent,
         career::LuaStartKeyOperand, career::LuaStartCurrentOperand, career::RestartKeyCall,
         career::IndexStartKeyCall, career::RestartCurrentCall, career::AvailableList, career::CurrentCollectionKey,
         career::EntrySignatures.data(), career::EntrySignatures.size()},
        {local::LocalPlayers, local::LocalPlayerCount, car::PlayerGetSimable, car::PlayerGetPort, car::QueryInterface,
         car::VehicleInterfaceKey, car::PVehicleVtable, encounter::VehicleActive, car::IsDestroyed, car::GetPosition,
         car::GetSimable, car::DisableDamage, local::LocalPlayerVtables, local::PlayerGetSimableSlot, local::PlayerGetPortSlot,
         local::SimableInterfaceOwner, car::GetPositionSlot, car::GetSimableSlot},
        {car::GetLights, car::EnableLights, car::DisableLights},
        {car::GetVehicleName, car::GetVehicleKey, car::SimableOwnerHandle, encounter::RacerInterfaceKey,
         car::SimableOwnerHandleSlot},
        {target::Construct, target::Set, target::Refresh, target::Destroy, target::Target, target::Active,
         ExecutableBytes(target::ConstructPrefix), ExecutableBytes(target::SetPrefix),
         ExecutableBytes(target::RefreshPrefix), ExecutableBytes(target::DestroyCode)},
        {offender::PerpetratorKey, offender::GetHeat, offender::SetHeat,
         {offender::HumanPerpetrator, offender::RacerPerpetrator, offender::RacecarPerpetrator, offender::Perpetrator},
         offender::Heat, ExecutableBytes(offender::PerpetratorKeyCode), ExecutableBytes(offender::GetHeatCode),
         ExecutableBytes(offender::SetHeatPrefix)},
        {offender::HumanUpdate, offender::HumanVtable + offender::HumanUpdateSlot,
         offender::HumanPerpetrator + offender::SetHeatSlot, offender::RacerPerpetrator + offender::SetHeatSlot,
         offender::HeatUpNotification, offender::HeatUpNotificationCall, offender::PerpetratorInterface,
         ExecutableBytes(offender::HumanUpdatePrefix), ExecutableBytes(offender::HeatUpNotificationPrefix)},
        {offender::PursuitVtable, offender::VehicleGetAI, offender::AIGetPursuit, offender::SetPursuitHeat,
         offender::PursuitHeatEscalationCall, offender::PursuitEscalationJumpCall,
         offender::VehicleAISlot, offender::AIPursuitSlot, offender::PursuitTarget, target::Target,
         offender::PursuitBaseHeat, offender::PursuitHeat, offender::PursuitMaximumHeat,
         ExecutableBytes(offender::VehicleGetAICode), ExecutableBytes(offender::AIGetPursuitCode),
         ExecutableBytes(offender::SetPursuitHeatPrefix)},
        {pursuit_start::CopManager, pursuit_start::CopVtable, pursuit_start::FindOrCreate,
         pursuit_start::ClearSuppression, pursuit_start::IsOver, pursuit_start::CopInterface,
         pursuit_start::SuppressionTime, pursuit_start::PoliceEnabled, pursuit_start::State, pursuit_start::CopCount,
         ExecutableBytes(pursuit_start::FindOrCreatePrefix), ExecutableBytes(pursuit_start::ClearSuppressionPrefix),
         ExecutableBytes(pursuit_start::IsOverPrefix)},
        {heavy::RoadPose, heavy::PlaceCall, heavy::Place, heavy::Join, exe_versions::steam_1001::feedback::SetGoal,
         gear::SpawnCop, gear::HashPreset, heavy::AimCall, heavy::Aim, heavy::Ram, heavy::QueueCanSpawnReturn, heavy::SetSpeed,
         heavy::InitSpawn, heavy::ProcessSpawn, heavy::FindLoaded,
         heavy::OfficerTable, heavy::Flee, heavy::DeployBlock,
         heavy::ConstructWave, heavy::ResetWave, heavy::CountSpawn, heavy::PlaceSupport,
         heavy::ActivateSupport, heavy::GetSupportKey, heavy::SetSupportKey, heavy::CountPursuer},
        {pursuit_start::CanSpawnPolice, pursuit_start::CopVtable + pursuit_start::CanSpawnPoliceSlot,
         pursuit_start::CanPursueAIVehicles, pursuit_start::CopVtable + pursuit_start::CanPursueAIVehiclesSlot,
         pursuit_start::PatrolAICandidatesReturn, ExecutableBytes(pursuit_start::CanSpawnPolicePrefix),
         ExecutableBytes(pursuit_start::CanPursueAIVehiclesPrefix)},
        {meters::Update, meters::UpdateCall, meters::CopSeenTimerReset, meters::Meters, meters::UnseenTime,
         meters::NearestCopUnseenTime, ExecutableBytes(meters::UpdatePrefix), ExecutableBytes(meters::UpdateCallCode)},
        {visibility::PlayerView, visibility::TestBounds, visibility::BoundsBody, visibility::InitializeTrace,
         visibility::Trace, visibility::ResolveHit, visibility::RigidBodyKey, visibility::ViewEnabled,
         visibility::ViewCamera, visibility::CameraPosition, visibility::ProjectionAngle, visibility::TraceResultKind,
         visibility::TraceResultObject, visibility::BodyPosition, visibility::BodyForward, visibility::BodyVelocity,
         ExecutableBytes(visibility::BoundsCode), ExecutableBytes(visibility::BoundsBodyPrefix),
         ExecutableBytes(visibility::InitializeTracePrefix), ExecutableBytes(visibility::TracePrefix),
         ExecutableBytes(visibility::ResolveHitPrefix)},
        {detector::Update, detector::ReadFloat, detector::ReadIntervalCall, detector::ReadCooldownCall,
         detector::DetectionRange, ExecutableBytes(detector::UpdatePrefix), ExecutableBytes(detector::ReadFloatPrefix)},
        {{pursuit_start::VehicleList, pursuit_start::OtherVehicleList}, pursuit_start::VehicleListCount, true},
        {{map::DistrictScreenVtable, map::WorldScreenVtable}, map::CreateEventIconsSlot, map::CreateEventIcons,
         map::FindEventCall, map::EventCompleted, map::EventCompletedCall, map::EventFlags, map::EventFlagsCall,
         map::MissionDescription, map::MissionDescriptionCall, map::BuildEventIcon, map::BuildEventIconCall,
         map::BuildSelectedEventIconCall, map::CreateEventSymbolCall, map::InvokeScreen,
         map::PackageFactoryVtable + map::FactoryLoadSlot, map::LoadAptPackage,
         map::CreateFreeroamIcons, map::ConstructItem, map::ConstructBinding, map::Allocate, map::Allocator,
         map::ProjectDistrict, map::ProjectWorld, map::GetIconSize,
         map::EventSignatures.data(), map::EventSignatures.size()},
        {pursuit_start::CopVtable + pursuit_start::StartPlayerSlot, pursuit_start::StartPlayer,
         pursuit_start::HumanVehicleAIVtable + pursuit_start::AISetPursuitSlot, pursuit_start::SetVehiclePursuit,
         pursuit_start::AIToSimableField, pursuit_start::AISetPursuitSlot, ExecutableBytes(pursuit_start::StartPlayerPrefix),
         ExecutableBytes(pursuit_start::SetVehiclePursuitPrefix)},
        {selection::EvaluateCandidate, selection::PursuitAttachmentVtable + selection::AttachPursuitSlot,
         selection::AttachPursuit, selection::CopPursuitAIVtable + selection::BeginCopPursuitSlot,
         selection::BeginCopPursuit, {selection::EvaluatePlayerCandidateCall, selection::EvaluateOtherCandidateCall},
         ExecutableBytes(selection::EvaluateCandidateBootstrapPrefix),
         ExecutableBytes(selection::AttachPursuitBootstrapPrefix),
         ExecutableBytes(selection::BeginCopPursuitBootstrapPrefix)}};
    static constexpr ExecutableBindings securom = {
        address::UserProfileSingleton, address::DatabaseSingleton, address::CarsSingleton, address::TreeNodeVtable,
        address::DALManagerInstance, layout::ProfileCarDB,
        address::ReadDatabaseInt, address::WriteDatabaseInt, address::MemcardLoad, address::MemcardDefaults,
        address::MemcardManagerSingleton, address::MemcardLoadFailed, 0,
        address::InitializeUserProfileStage, address::CreatePresetCarRecord, address::CreateOwnedCarRecord,
        address::ConstructPresetRideAttrib, address::ConstructFrontendAttrib, address::DestroyAttribInstance,
        address::GetAttribData, address::ExecuteDALQuery, address::GetDALInt, address::InitializeCars,
        address::DestroyCars, address::SelectCars, address::SellGarage, address::GarageDialogResult,
        {address::ExecuteRemoveCustomizableCar, address::SelectGarageRow, address::ActivateGarageRow,
         address::RefreshGarage, address::SetGarageControls, address::ProcessFrontendTransitions,
         address::BuildMenuTree, address::DestroyMenuTree, address::InvokeScreenStringMethod, address::RefreshMenuScreen},
        address::CarLabel, address::CarFrontend, address::FrontendManufacturer, address::ManufacturerLabel,
        address::CarUnlock, address::AppendCarRow,
        address::StockCarsVtable, address::PinkSlipCarsVtable, address::CustomizableCarsVtable,
        ExecutableBytes(address::ReadDatabaseIntPrefix), ExecutableBytes(address::WriteDatabaseIntPrefix),
        ExecutableBytes(address::CreateOwnedCarRecordPrefix),
        address::LanguageTable, address::FEManagerSingleton, address::FindScreen, address::InvokeScreenMethod,
        address::SetCarHeat, address::FindLanguageString, address::RawLanguageLookup, address::GetLanguageString,
        true, true, true, false,
        {stock::address::LoadCarsVaultsStageRunSlot, stock::address::LoadCarsVaultsStageRun,
         stock::address::ReadWholeFile, stock::address::MountVpak, stock::address::FreeFileBuffer,
         stock::address::CarsVault, stock::address::CarsVaultAllocatorContext,
         ExecutableBytes(stock::LoadCarsVaultsStageRunSignature), ExecutableBytes(stock::ReadWholeFilePrefix),
         ExecutableBytes(stock::MountVpakPrefix), ExecutableBytes(stock::FreeFileBufferPrefix)},
        {address::PlayerMinimapUpdateCall, address::UpdatePlayerMinimapMarker, address::PlayerMinimapColorCall,
         address::SetObjectColor, address::MinimapPoliceFlashColor, layout::MinimapPlayerMarker,
         ExecutableBytes(address::PlayerMinimapMarkerPrefix), ExecutableBytes(address::PlayerMinimapColorCallSignature),
         ExecutableBytes(address::SetObjectColorPrefix),
         ExecutableBytes(address::MinimapPoliceFlashColorPrefix), nullptr},
        {address::PoliceMinimapUpdateCall, address::UpdatePoliceMinimapMarkers, address::AcquireMinimapMarker,
         address::PlaceMinimapMarker, address::GetMinimapVehicleCoordinates, address::SetMarkerTexture,
         ExecutableBytes(address::PoliceMinimapMarkersPrefix), ExecutableBytes(address::AcquireMinimapMarkerPrefix),
         ExecutableBytes(address::PlaceMinimapMarkerPrefix), ExecutableBytes(address::MinimapVehicleCoordinatesPrefix),
         ExecutableBytes(address::SetMarkerTexturePrefix)},
        {world::address::EncounterManager, world::address::EncounterInterfaceVtable, world::address::Spawn,
         world::address::FindVehicle, world::address::FindPending, world::address::RequestDespawn,
         vehicle::address::PVehicleVtable, world::layout::EncounterInterface, world::address::HashString,
         {}, {}, {}, {}, {}},
        {world::address::EncounterServiceSlot, world::address::EncounterService, world::address::EncounterDestroyCall,
         world::address::EncounterDestroy, world::address::CleanupKeepVehicleCall, world::address::KeepVehicle,
         world::layout::ServiceIdentifier, {}, {}, {}},
        {police_radio::address::FederalVehicleCompare, vehicle::address::PVehicleVtable,
         vehicle::address::GetVehicleKey, vehicle::layout::GetVehicleKeySlot, {}},
        {mission::address::BootGameplayCall, mission::address::LoadGameplay, mission::address::GlobalGameplayManager,
         mission::address::GlobalResourceAllocator, mission::address::FinishRaceTypeRegistrationCall,
         mission::address::LuaPushString, mission::address::LuaPushNumber, mission::address::LuaSetTable,
         mission::address::LuaSetTop, stock::address::RequestResourceFile, stock::address::IsResourceComplete,
         ExecutableBytes(mission::LoadGameplaySignature), ExecutableBytes(mission::LuaPushStringSignature),
         ExecutableBytes(mission::LuaPushNumberSignature), ExecutableBytes(mission::LuaSetTableSignature),
         ExecutableBytes(mission::LuaSetTopSignature), ExecutableBytes(mission::RequestResourceSignature),
         ExecutableBytes(mission::ResourceCompleteSignature)},
        {mission::address::CurrentHub, mission::address::CareerHubVtable, mission::address::StartEventFromKey,
         mission::address::EventDatabase, mission::address::FindEventParameters, mission::address::PlaceLocalPlayer,
         mission::address::PlacementStreamingContext, mission::address::GetStartPosition,
         mission::address::GetStartForward, mission::address::Status, mission::address::StatusVtable,
         mission::address::ParametersVtable, mission::address::InitializeStatusSlot, mission::address::InitializeStatus,
         mission::address::SendScriptMessage, mission::address::GameStatus, mission::address::GameStatusVtable,
         mission::address::GetLoadingStatus, mission::address::FindGameplayElement, mission::address::ConstraintVtable,
         mission::address::TimerListenerVtable, mission::address::AwardEventCash, mission::address::AwardEventCashCall,
         address::FindAttribCollection, address::ConstructAttribInstance, ExecutableBytes(mission::InitializeSignature),
         ExecutableBytes(mission::SendSignature), ExecutableBytes(mission::LoadingStatusSignature),
         ExecutableBytes(mission::PlacementSignature), ExecutableBytes(mission::FindGameplayElementSignature),
         ExecutableBytes(mission::StartEventSignature), ExecutableBytes(mission::FindEventSignature),
         ExecutableBytes(mission::AwardEventCashSignature)},
        {stockCareer::RefreshAvailable, stockCareer::RefreshAvailableSlot, stockCareer::ClearList,
         stockCareer::AppendAvailable, stockCareer::FindById, stockCareer::FindRaceByKey, stockCareer::NearbyEvent,
         stockCareer::NearbyEventSlot, stockCareer::EngageEvent, stockCareer::EngageEventSlot, stockCareer::StartCurrent,
         stockCareer::LuaStartKeyOperand, stockCareer::LuaStartCurrentOperand, stockCareer::RestartKeyCall,
         stockCareer::IndexStartKeyCall, stockCareer::RestartCurrentCall, career_event::layout::AvailableList,
         career_event::layout::CurrentCollectionKey, career_event::EntrySignatures.data(),
         career_event::EntrySignatures.size()},
        {vehicle::address::LocalPlayers, vehicle::address::LocalPlayerCount, vehicle::address::PlayerGetSimable,
         vehicle::address::PlayerGetPort, vehicle::address::QueryInterface, vehicle::address::VehicleInterfaceKey,
         vehicle::address::PVehicleVtable, world::address::VehicleActive, vehicle::address::IsDestroyed, 0, 0,
         vehicle::address::DisableDamage,
         vehicle::LocalPlayerVtables, vehicle::layout::PlayerGetSimableSlot, vehicle::layout::PlayerGetPortSlot,
         vehicle::layout::InterfaceOwner, world::layout::VehiclePosition, world::layout::VehicleSimable},
        {vehicle::address::GetLights, vehicle::address::EnableLights, vehicle::address::DisableLights},
        {vehicle::address::GetVehicleName, vehicle::address::GetVehicleKey, vehicle::address::SimableOwnerHandle,
         world::address::RacerInterfaceKey, vehicle::layout::SimableOwnerHandle},
        {police_pursuit::address::TargetConstructor, police_pursuit::address::TargetSet,
         pursuit::address::RefreshTarget, police_pursuit::address::TargetDestructor,
         pursuit::layout::TargetSimable, pursuit::layout::TargetActive, {}, {}, {}, {}},
        {heat::address::PerpetratorKey, heat::address::GetHeat, heat::address::SetHeat,
         {heat::address::HumanPerpetrator, heat::address::RacerPerpetrator, heat::address::RacecarPerpetrator,
          heat::address::Perpetrator}, heat::layout::Heat, {}, {}, {}},
        {heat::address::HumanUpdate, heat::address::HumanUpdateSlot, heat::address::HumanSetHeatSlot,
         heat::address::RacerSetHeatSlot, heat::address::HeatUpNotification, heat::address::HeatUpNotificationCall,
         heat::layout::PerpetratorInterface, {}, {}},
        {0, 0, 0, heat::address::SetPursuitHeat, heat::address::PursuitHeatEscalationCall,
         heat::address::PursuitEscalationJumpCall, world::layout::VehicleAI, world::layout::AIPursuit,
         police_pursuit::layout::PursuitTarget, pursuit::layout::TargetSimable, heat::layout::PursuitBaseHeat,
         heat::layout::PursuitHeat, heat::layout::PursuitMaximumHeat, {}, {}, {}},
        {police_pursuit::address::CopManager, world::address::CopInterfaceVtable,
         police_pursuit::address::FindOrCreatePursuit, police_pursuit::address::ClearPoliceSuppression,
         police_pursuit::address::IsPursuitOver, police_pursuit::layout::CopManagerInterface,
         police_pursuit::layout::ManagerSuppressionTime, police_pursuit::layout::ManagerPoliceEnabled,
         police_pursuit::layout::PursuitState, police_pursuit::layout::PursuitCopCount, {}, {}, {}},
        {stockHeavy::RoadPose, stockHeavy::PlaceCall, stockHeavy::Place, stockHeavy::Join,
         police_pursuit::address::SetAIGoal, equipment_support::air::SpawnCop, equipment_support::spikes::HashPreset,
         stockHeavy::AimCall, stockHeavy::Aim, stockHeavy::Ram, equipment_support::air::QueueCanSpawnReturn,
         stockHeavy::SetSpeed,
         stockHeavy::InitSpawn, stockHeavy::ProcessSpawn, stockHeavy::FindLoaded,
         stockHeavy::OfficerTable, stockHeavy::Flee, stockHeavy::DeployBlock,
         stockHeavy::ConstructWave, stockHeavy::ResetWave, stockHeavy::CountSpawn, stockHeavy::PlaceSupport,
         stockHeavy::ActivateSupport, stockHeavy::GetSupportKey, stockHeavy::SetSupportKey, stockHeavy::CountPursuer},
        {police_pursuit::address::CanSpawnPolice, police_pursuit::address::CanSpawnPoliceSlot,
         police_pursuit::address::CanPursueAIVehicles, police_pursuit::address::CanPursueAIVehiclesSlot,
         police_pursuit::address::PatrolAICandidatesReturn, {}, {}},
        {police_pursuit::address::UpdateMeters, police_pursuit::address::UpdateMetersCall,
         police_pursuit::address::CopSeenTimerReset, police_pursuit::layout::PursuitMeters,
         police_pursuit::layout::PursuitUnseenTime, police_pursuit::layout::PursuitNearestCopUnseenTime, {}, {}},
        {police_pursuit::address::PlayerView, police_pursuit::address::TestViewBounds,
         police_pursuit::address::TestViewBoundsBody, police_pursuit::address::InitializeTraceResult,
         police_pursuit::address::Trace, police_pursuit::address::ResolveTraceVehicle, police_pursuit::address::RigidBodyKey,
         police_pursuit::layout::ViewEnabled, police_pursuit::layout::ViewCamera, police_pursuit::layout::CameraPosition,
         police_pursuit::layout::ViewProjectionAngle, police_pursuit::TraceResultKind, police_pursuit::TraceResultObject,
         police_pursuit::layout::BodyPosition, police_pursuit::layout::BodyForward,
         player_cop_adapter::layout::BodyVelocity, {}, {}, {}, {}, {}},
        {radar_detector::address::Update, radar_detector::address::ReadFloat, radar_detector::address::ReadIntervalCall,
         radar_detector::address::ReadCooldownCall, radar_detector::address::DetectionRange, {}, {}},
        {{police_pursuit::address::VehicleLists, police_pursuit::address::OtherVehicleList},
         police_pursuit::layout::VehicleListCount, false},
        {world_map::ScreenVtables, world_map::layout::CreateEventIcons, stockMap::CreateEventIcons,
         stockMap::FindEventCall, stockMap::EventCompleted, stockMap::EventCompletedCall, stockMap::EventFlags,
         stockMap::EventFlagsCall, stockMap::MissionDescription, stockMap::MissionDescriptionCall,
         stockMap::BuildEventIcon, stockMap::BuildEventIconCall, stockMap::BuildSelectedEventIconCall,
         stockMap::CreateEventSymbolCall, stockMap::InvokeScreen,
         asset_loading::vtable::AptAuxAssetPackageFactory + asset_loading::slot::FactoryLoad, stockMap::LoadAptPackage,
         stockMap::CreateFreeroamIcons, stockMap::ConstructItem, stockMap::ConstructBinding, stockMap::Allocate, stockMap::Allocator,
         stockMap::ProjectDistrict, stockMap::ProjectWorld, stockMap::GetIconSize,
         world_map::EntrySignatures.data(), world_map::EntrySignatures.size()},
        {pursuit::address::StartPlayerPursuitSlot, pursuit::address::StartPlayerPursuit,
         pursuit::address::HumanSetPursuitSlot, pursuit::address::SetVehiclePursuit,
         pursuit::layout::AIToSimableField, pursuit::layout::SetVehiclePursuit, {}, {}},
        {pursuit::address::EvaluateCandidate, pursuit::address::AttachPursuitSlot, pursuit::address::AttachPursuit,
         pursuit::address::BeginCopPursuitSlot, pursuit::address::BeginCopPursuit,
         pursuit::EvaluateCandidateCalls, {}, {}, {}}};
    static_assert(visibility::TraceResultSize == police_pursuit::TraceResultSize);
    static_assert(target::StorageSize == police_pursuit::layout::TargetStorageSize);
    static const auto* const selected = exe_versions::steam_1001::IdentifyHost() == exe_versions::steam_1001::Host::Steam1001
        ? &steam : &securom;
    return *selected;
}

inline bool VerifyProfileDatabase(const ExecutableBindings& contract)
{
    return MatchesExecutableSignature(contract.readInt, contract.readIntPrefix) &&
           MatchesExecutableSignature(contract.writeInt, contract.writeIntPrefix);
}

inline bool VerifyProfileLoadStatus(const ExecutableBindings& contract)
{
    return MatchesBytes(contract.hasLoadError, exe_versions::steam_1001::car_database::HasLoadErrorPrefix);
}

inline bool VerifyOwnedCarConstructor(const ExecutableBindings& contract)
{
    return MatchesExecutableSignature(contract.createOwned, contract.ownedPrefix);
}

inline bool VerifyPresetConstructor(const ExecutableBindings& contract)
{
    namespace db = exe_versions::steam_1001::car_database;
    return MatchesBytes(contract.createPreset, db::CreatePresetPrefix) &&
           MatchesBytes(contract.presetAttrib, db::ConstructPresetRidePrefix) &&
           MatchesBytes(contract.attribData, db::FindAttributePrefix) &&
           MatchesBytes(contract.destroyAttrib, db::DestroyAttribPrefix);
}
}
