#pragma once

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08
{
// Immutable selection for the current executable. Callers use the same operations
// on every host; zero denotes a native operation not available on this profile.
struct ExecutableSignature
{
    const unsigned char* bytes;
    std::size_t size;
};

struct CarsVaultBindings
{
    std::uintptr_t stageSlot, stageRun, readFile, mountVpak, freeBuffer, vault, allocatorContext;
    ExecutableSignature stageSignature, readPrefix, mountPrefix, freePrefix;
};

struct PlayerMinimapBindings
{
    std::uintptr_t updateCall, update, colorCall, setColor, flashColor;
    std::size_t markerOffset;
    ExecutableSignature updatePrefix, colorCallSignature, setColorPrefix, flashColorPrefix;
    bool (*hasEmergencyLights)(const void* vehicle);
};

struct WorldMinimapBindings
{
    std::uintptr_t updateCall, update, acquire, place, coordinates, setTexture;
    ExecutableSignature updatePrefix, acquirePrefix, placePrefix, coordinatesPrefix, setTexturePrefix;
};

struct EncounterBindings
{
    std::uintptr_t manager, interfaceVtable, spawn, findVehicle, findPending, requestDespawn, vehicleVtable;
    std::size_t interfaceOffset;
    std::uintptr_t hashName;
    ExecutableSignature spawnPrefix, findVehiclePrefix, findPendingPrefix, requestDespawnPrefix, hashNamePrefix;
};

struct FederalVoiceBindings
{
    std::uintptr_t compare, vehicleVtable, vehicleKey;
    std::size_t vehicleKeySlot;
    ExecutableSignature collectionRead;
};

struct MissionAssetBindings
{
    std::uintptr_t bootCall, loadGameplay, gameplayManager, allocator;
    std::uintptr_t registerTypeCall, luaPushString, luaPushNumber, luaSetTable, luaSetTop;
    std::uintptr_t requestResource, resourceComplete;
    ExecutableSignature loadPrefix, pushStringPrefix, pushNumberPrefix, setTablePrefix, setTopPrefix;
    ExecutableSignature requestPrefix, completePrefix;
};

struct MissionBindings
{
    std::uintptr_t hub, hubVtable, startEvent, database, findParameters, placement, streamingContext;
    std::uintptr_t startPosition, startForward, status, statusVtable, parametersVtable, initializeSlot, initialize;
    std::uintptr_t send, gameStatus, gameStatusVtable, loading, findElement, constraintVtable, timerListenerVtable;
    std::uintptr_t awardCash, awardCashCall, findAttribCollection, constructAttribInstance;
    ExecutableSignature initializePrefix, sendPrefix, loadingPrefix, placementPrefix, findElementPrefix;
    ExecutableSignature startEventPrefix, findParametersPrefix, awardCashPrefix;
};

struct ExecutableBindings
{
    std::uintptr_t profileSingleton, databaseSingleton, carsSingleton, treeNodeVtable, dalManager;
    std::size_t carDatabaseOffset;
    std::uintptr_t readInt, writeInt, memcardLoad, memcardDefaults, memcardManager, loadFailureFlag, hasLoadError;
    std::uintptr_t initProfile, createPreset, createOwned, presetAttrib, frontendAttrib, destroyAttrib, attribData;
    std::uintptr_t executeQuery, getDalInt, carsInitialize, carsDestroy, carsSelect, sellGarage, garageDialogResult;
    struct Garage
    {
        std::uintptr_t executeRemove, selectRow, activateRow, refresh, setControls, processTransitions;
        std::uintptr_t buildTree, destroyTree, invokeString, refreshScreen;
    } garage;
    std::uintptr_t carLabel, carFrontend, manufacturer, manufacturerLabel, carUnlock, appendRow;
    std::uintptr_t stockQuery, pinkSlipQuery, ownedQuery;
    // Unavailable adjuncts do not change the stored role or native car selection.
    ExecutableSignature readIntPrefix, writeIntPrefix, ownedPrefix;
    std::uintptr_t languageTable, feManagerSingleton, findScreen, invokeScreenMethod, setCarHeat;
    std::uintptr_t findLanguageString, rawLanguageLookup, getLanguageString;
    bool hasShowroomRestore, hasCareerEventRefresh, hasOwnedPresetMigration, preflightCatalog;
    CarsVaultBindings carsVault;
    PlayerMinimapBindings playerMinimap;
    WorldMinimapBindings worldMinimap;
    EncounterBindings encounter;
    struct WorldLifecycle
    {
        std::uintptr_t serviceSlot, service, destroyCall, destroy, keepCall, keepVehicle;
        std::size_t serviceIdentifier;
        ExecutableSignature servicePrefix, destroyPrefix, keepPrefix;
    } worldLifecycle;
    FederalVoiceBindings federalVoice;
    MissionAssetBindings missionAssets;
    MissionBindings mission;
    struct CareerEvents
    {
        std::uintptr_t refresh, refreshSlot, clear, append, findById, findRaceByKey;
        std::uintptr_t nearby, nearbySlot, engage, engageSlot, startCurrent;
        std::uintptr_t luaStartKey, luaStartCurrent, restartKey, indexStartKey, restartCurrent;
        std::size_t availableList, currentCollectionKey;
        const vehicle::EntrySignature* signatures;
        std::size_t signatureCount;
    } careerEvents;
    struct PlayerVehicle
    {
        std::uintptr_t players, playerCount, getPlayerSimable, getPlayerPort, queryInterface, vehicleKey,
            vehicleVtable, active, destroyed, position, getVehicleSimable, disableDamage;
        const std::array<std::uintptr_t, 3>& playerVtables;
        std::size_t playerSimableSlot, playerPortSlot, simableOwner, vehiclePositionSlot, vehicleSimableSlot;
    } playerVehicle;
    struct VehicleLights
    {
        std::uintptr_t get, enable, disable;
    } vehicleLights;
    struct VehicleIdentity
    {
        std::uintptr_t name, modelKey, ownerHandle, racerInterfaceKey;
        std::size_t ownerHandleSlot;
    } vehicleIdentity;
    struct PursuitTarget
    {
        std::uintptr_t construct, set, refresh, destroy;
        std::size_t target, active;
        ExecutableSignature constructPrefix, setPrefix, refreshPrefix, destroyCode;
    } pursuitTarget;
    struct VehicleHeat
    {
        std::uintptr_t perpetratorKey, get, set;
        std::array<std::uintptr_t, 4> perpetratorVtables;
        std::size_t heat;
        ExecutableSignature keyCode, getCode, setPrefix;
    } vehicleHeat;
    struct PlayerHeat
    {
        std::uintptr_t update, updateSlot, humanSetSlot, racerSetSlot, notification, notificationCall;
        std::size_t perpetrator;
        ExecutableSignature updatePrefix, notificationPrefix;
    } playerHeat;
    struct PursuitHeat
    {
        std::uintptr_t pursuitVtable, vehicleAI, aiPursuit, set, escalationCall, escalationJumpCall;
        std::size_t vehicleAISlot, aiPursuitSlot, target, targetSimable, base, current, maximum;
        ExecutableSignature vehicleAICode, aiPursuitCode, setPrefix;
    } pursuitHeat;
    struct PursuitStart
    {
        std::uintptr_t copManager, copVtable, findOrCreate, clearSuppression, isOver;
        std::size_t copInterface, suppressionTime, policeEnabled, state, copCount;
        ExecutableSignature findPrefix, clearPrefix, isOverPrefix;
    } pursuitStart;
    struct HeavySupport
    {
        std::uintptr_t roadPose, placeCall, place, join, setGoal, spawn, hashPreset;
        std::uintptr_t aimCall, aim, ram, queueCanSpawnReturn, setSpeed;
        std::uintptr_t initSpawn, processSpawn, findLoaded, officerTable, flee, deployBlock;
        std::uintptr_t constructWave, resetWave, countSpawn, placeSupport, activateSupport;
        std::uintptr_t getSupportKey, setSupportKey, countPursuer;
    } heavySupport;
    struct PursuitDispatch
    {
        std::uintptr_t canSpawn, canSpawnSlot, canPursueAI, canPursueAISlot, patrolCandidatesReturn;
        ExecutableSignature spawnPrefix, pursueAIPrefix;
    } pursuitDispatch;
    struct PursuitMeters
    {
        std::uintptr_t update, updateCall, copSeenReset;
        std::size_t meters, unseenTime, nearestCopUnseenTime;
        ExecutableSignature updatePrefix, callCode;
    } pursuitMeters;
    struct PursuitVisibility
    {
        std::uintptr_t playerView, testBounds, boundsBody, initializeTrace, trace, resolveHit, rigidBodyKey;
        std::size_t viewEnabled, viewCamera, cameraPosition, projectionAngle, resultKind, resultObject,
            bodyPosition, bodyForward, bodyVelocity;
        ExecutableSignature boundsCode, boundsBodyPrefix, initializeTracePrefix, tracePrefix, resolveHitPrefix;
    } pursuitVisibility;
    struct RadarDetector
    {
        std::uintptr_t update, readFloat, intervalCall, cooldownCall, range;
        ExecutableSignature updatePrefix, readPrefix;
    } radarDetector;
    struct PursuitRoster
    {
        std::array<std::uintptr_t, 2> lists;
        std::size_t countOffset;
        bool standalone;
    } pursuitRoster;
    struct WorldMapEvents
    {
        std::array<std::uintptr_t, 2> screenVtables;
        std::size_t createEventIconsSlot;
        std::uintptr_t createEventIcons, findEventCall, eventCompleted, eventCompletedCall, eventFlags, eventFlagsCall,
            missionDescription, missionDescriptionCall, buildEventIcon, buildEventIconCall,
            buildSelectedEventIconCall, createEventSymbolCall, invokeScreen, factoryLoadSlot, loadAptPackage;
        std::uintptr_t createFreeroamIcons, constructItem, constructBinding, allocate, allocator,
            projectDistrict, projectWorld, getIconSize;
        const vehicle::EntrySignature* signatures;
        std::size_t signatureCount;
    } worldMapEvents;
    struct PlayerPursuitProtection
    {
        std::uintptr_t startSlot, start, setSlot, set;
        std::size_t aiToSimable, setPursuitSlot;
        ExecutableSignature startPrefix, setPrefix;
    } playerPursuitProtection;
    struct PursuitTargetSelection
    {
        std::uintptr_t evaluate, attachSlot, attach, beginSlot, begin;
        std::array<std::uintptr_t, 2> evaluateCalls;
        ExecutableSignature evaluatePrefix, attachPrefix, beginPrefix;
    } pursuitTargetSelection;
};


template<class Signature>
constexpr NativeFunction<Signature> BoundFunction(const NativeFunction<Signature>&, std::uintptr_t address)
{
    return NativeFunction<Signature>{address};
}
}
