#pragma once

#include <NFSMODSDK/Game.UC08/Frontend/MenuIds.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08
{
// Preferred VAs for the fingerprint below. Keep binary locations in this profile.
namespace address
{
inline constexpr std::uintptr_t PreferredBase = 0x00400000;
inline constexpr std::uintptr_t ImageSize = 0x02C715D0;
inline constexpr std::array<unsigned char, 32> ExecutableSha256 = {
    0x6C, 0xAE, 0xD7, 0x2E, 0xD5, 0x3F, 0xD9, 0x60, 0x3C, 0x88, 0x15, 0xD4, 0xF3, 0x1E, 0x3D, 0xE8,
    0x50, 0xA9, 0xB9, 0xE4, 0x08, 0x48, 0xC9, 0x1E, 0x72, 0x00, 0xE0, 0xE8, 0x98, 0xAF, 0x95, 0xB4};

inline constexpr std::uintptr_t PublishPauseList = 0x00598035;
inline constexpr std::uintptr_t SetMenuTree = 0x0056F280;
inline constexpr std::uintptr_t ReplaceMenuTree = 0x0056F590;
inline constexpr std::uintptr_t PauseSelection = 0x005B0700;
inline constexpr std::uintptr_t PauseSelectionSlot = 0x00BF0184;
inline constexpr std::uintptr_t TreeNodeVtable = 0x00BECE6C;
inline constexpr std::uintptr_t CarsVtable = 0x00BF2C4C;
inline constexpr std::uintptr_t CarsSingleton = 0x00DAE21C;
inline constexpr std::uintptr_t InitializeCars = 0x00575780;
inline constexpr std::uintptr_t DestroyCars = 0x00585BD0;
inline constexpr std::uintptr_t SelectCars = 0x0059F740;
inline constexpr std::uintptr_t InitializeCarLot = 0x005BB930;
inline constexpr std::uintptr_t SelectCarLot = 0x00575A80;
inline constexpr std::uintptr_t InitializeMyCars = 0x005BBC90;
inline constexpr std::uintptr_t SelectMyCars = 0x005B5B70;
inline constexpr std::uintptr_t SellGarage = 0x00575C30;
inline constexpr std::uintptr_t GarageDialogResult = 0x005BBF10;
inline constexpr std::uintptr_t RemoveCustomizableCarVtable = 0x00BE7E28;
inline constexpr std::uintptr_t ExecuteRemoveCustomizableCar = 0x0052E110;
inline constexpr std::array<std::uintptr_t, 2> GarageOwnedCountQueryCalls = {0x005BC04E, 0x005BC42A};
inline constexpr std::array<unsigned char, 8> SellGaragePrefix = {0x56, 0x57, 0x8B, 0x3D, 0x70, 0x75, 0x34, 0x01};
inline constexpr std::array<unsigned char, 7> GarageDialogResultPrefix = {0x6A, 0xFF, 0x68, 0xC9, 0xF7, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 9> ExecuteRemoveCustomizableCarPrefix = {
    0x8B, 0x41, 0x08, 0x8B, 0x0D, 0x24, 0x1F, 0xDA, 0x00};
inline constexpr std::uintptr_t MyCarsVtable = 0x00BF306C;
inline constexpr std::uintptr_t SelectGarageRow = 0x005B6130;
inline constexpr std::uintptr_t ActivateGarageRow = 0x005A05E0;
inline constexpr std::uintptr_t RefreshGarage = 0x00586E70;
inline constexpr std::uintptr_t ProcessFrontendTransitions = 0x0057E680;
inline constexpr std::uintptr_t SetGarageControls = 0x00575E80;
inline constexpr std::uintptr_t BuildMenuTree = 0x00597240;
inline constexpr std::uintptr_t DestroyMenuTree = 0x0041C240;
inline constexpr std::uintptr_t InvokeScreenStringMethod = 0x0054F100;
inline constexpr std::uintptr_t RefreshMenuScreen = 0x00561160;
// All three confirmed removal paths update selection before refreshing the garage.
inline constexpr std::array<std::uintptr_t, 3> GarageRemovalSelectCalls = {0x005BC01C, 0x005BC276, 0x005BC3F8};
inline constexpr std::array<std::uintptr_t, 3> GarageRemovalActivateCalls = {0x005BC02A, 0x005BC284, 0x005BC406};
inline constexpr std::array<std::uintptr_t, 4> GarageRemovalRefreshCalls = {
    0x005BC0AC, 0x005BC29B, 0x005BC2BD, 0x005BC488};
inline constexpr std::array<unsigned char, 6> SelectGarageRowPrefix = {0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C};
inline constexpr std::array<unsigned char, 7> ActivateGarageRowPrefix = {0x6A, 0xFF, 0x68, 0x08, 0xEB, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> RefreshGaragePrefix = {0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x10};
inline constexpr std::array<unsigned char, 6> ProcessFrontendTransitionsPrefix = {0x53, 0x56, 0x8B, 0xF1, 0x33, 0xDB};
inline constexpr std::array<unsigned char, 6> SetGarageControlsPrefix = {0xFF, 0x25, 0x7C, 0xC0, 0xD9, 0x01};
inline constexpr std::array<unsigned char, 7> BuildMenuTreePrefix = {0x6A, 0xFF, 0xE9, 0xFF, 0x70, 0xFB, 0xFF};
inline constexpr std::array<unsigned char, 5> DestroyMenuTreePrefix = {0x56, 0x8B, 0xF1, 0x8B, 0x06};
inline constexpr std::array<unsigned char, 6> InvokeScreenStringMethodPrefix = {0xFF, 0x25, 0x90, 0x11, 0xDA, 0x01};
inline constexpr std::array<unsigned char, 9> RefreshMenuScreenPrefix = {
    0x6A, 0x00, 0x6A, 0x00, 0xE9, 0x87, 0xB8, 0xED, 0xFF};

inline constexpr std::uintptr_t UserProfileSingleton = 0x00DA1F24;
inline constexpr std::uintptr_t AllocateCarRecord = 0x00524EC0;
inline constexpr std::uintptr_t InitializeCarRecord = 0x0051DB40;
inline constexpr std::uintptr_t CreatePresetCarRecord = 0x00524F00;
inline constexpr std::uintptr_t CreateOwnedCarRecord = 0x0052D220;
inline constexpr std::array<unsigned char, 6> CreateOwnedCarRecordPrefix = {0xFF, 0x25, 0x78, 0x0D, 0xDA, 0x01};
inline constexpr std::uintptr_t GetCarCustomization = 0x005188D0;
inline constexpr std::uintptr_t ConstructCarRide = 0x004EE650;
inline constexpr std::uintptr_t DestroyCarRide = 0x004F9F90;
inline constexpr std::uintptr_t LoadCarRidePreset = 0x008881A0;
inline constexpr std::uintptr_t ApplyCarRide = 0x00518C90;
inline constexpr std::uintptr_t SetCustomizationVehicle = 0x0051E730;
inline constexpr std::uintptr_t CarIsUnlocked = 0x0051E290;
inline constexpr std::uintptr_t CarIsUnlockedSlot = 0x01DA1B24;
inline constexpr std::uintptr_t CarIsUnlockedTarget = 0x01E14BE0;
inline constexpr std::uintptr_t CarLabel = 0x00529AD0;
inline constexpr std::uintptr_t CarFrontend = 0x0051DE00;
inline constexpr std::uintptr_t CarUnlock = 0x0051DEE0;
inline constexpr std::uintptr_t FrontendManufacturer = 0x0051E020;
inline constexpr std::uintptr_t ManufacturerLabel = 0x005187F0;
inline constexpr std::uintptr_t AppendCarRow = 0x0052F650;
inline constexpr std::uintptr_t DALManagerInstance = 0x00D2F468;
inline constexpr std::uintptr_t ExecuteDALQuery = 0x00519AE0;
inline constexpr std::uintptr_t GetDALInt = 0x005197D0;
inline constexpr std::uintptr_t GetDALFloat = 0x00519610;
inline constexpr std::uintptr_t SetDALInt = 0x00519830;
inline constexpr std::uintptr_t ReadDatabaseInt = 0x00820A80;
inline constexpr std::uintptr_t WriteDatabaseInt = 0x00821A30;
inline constexpr std::uintptr_t DatabaseSingleton = 0x0129841C;
inline constexpr std::uintptr_t GetCarSelection = 0x005E61A0;
inline constexpr std::uintptr_t SetSelectedCar = 0x005E8AE0;
inline constexpr std::array<unsigned char, 7> ReadDatabaseIntPrefix = {0x6A, 0xFF, 0x68, 0x48, 0x5F, 0xBB, 0x00};
inline constexpr std::array<unsigned char, 7> WriteDatabaseIntPrefix = {0x6A, 0xFF, 0x68, 0x48, 0x5F, 0xBB, 0x00};
inline constexpr std::array<unsigned char, 6> SetDALIntPrefix = {0x80, 0x79, 0x49, 0x00, 0x74, 0x0E};
inline constexpr std::array<unsigned char, 5> GetCarSelectionPrefix = {0xE9, 0xA3, 0x0E, 0xF8, 0xFF};
inline constexpr std::array<unsigned char, 6> SetSelectedCarPrefix = {0xFF, 0x25, 0x3C, 0x1F, 0xDA, 0x01};
inline constexpr std::uintptr_t StockCarsVtable = 0x00BE8438;
inline constexpr std::uintptr_t PinkSlipCarsVtable = 0x00BE83B4;
inline constexpr std::uintptr_t CustomizableCarsVtable = 0x00BE83C4;

inline constexpr std::uintptr_t ConstructVehicleAttrib = 0x004575F0;
inline constexpr std::uintptr_t ConstructFrontendAttrib = 0x0051CF80;
inline constexpr std::uintptr_t ConstructPresetRideAttrib = 0x00410780;
inline constexpr std::uintptr_t GetAttribData = 0x00464980;
inline constexpr std::uintptr_t FindAttribCollection = 0x004649F0;
inline constexpr std::uintptr_t ConstructAttribInstance = 0x00462C60;
inline constexpr std::uintptr_t FindLanguageString = 0x00550E00;
inline constexpr std::uintptr_t DestroyAttribInstance = 0x00468840;
inline constexpr std::uintptr_t PlayerMinimapColorCall = 0x005C6D5E;
inline constexpr std::uintptr_t UpdatePlayerMinimapMarker = 0x005C6CC0;
inline constexpr std::uintptr_t PlayerMinimapUpdateCall = 0x005D0E18;
inline constexpr std::uintptr_t PoliceMinimapUpdateCall = 0x005D0E3C;
inline constexpr std::uintptr_t UpdatePoliceMinimapMarkers = 0x005CCB10;
inline constexpr std::uintptr_t AcquireMinimapMarker = 0x005C1A20;
inline constexpr std::uintptr_t PlaceMinimapMarker = 0x005C1BD0;
inline constexpr std::uintptr_t GetMinimapVehicleCoordinates = 0x005CC260;
inline constexpr std::uintptr_t SetMarkerTexture = 0x0054DC30;
inline constexpr std::uintptr_t MinimapPoliceFlashColor = 0x005C1F60;
inline constexpr std::uintptr_t SetObjectColor = 0x0054DB80;
inline constexpr std::uintptr_t UserProfileInitializeSlot = 0x00BFC71C;
inline constexpr std::uintptr_t InitializeUserProfileStage = 0x005F75B0;
inline constexpr std::uintptr_t CreateUserProfile = 0x0052E480;
inline constexpr std::uintptr_t MemcardLoadSlot = 0x00BEF9E8;
inline constexpr std::uintptr_t MemcardLoad = 0x00579620;
inline constexpr std::uintptr_t MemcardDefaultsSlot = 0x00BEFA34;
inline constexpr std::uintptr_t MemcardDefaults = 0x0056C0C0;
inline constexpr std::uintptr_t MemcardLoadFailed = 0x00DAD464;
inline constexpr std::uintptr_t MemcardManagerSingleton = 0x00DAD450;
inline constexpr std::uintptr_t MemcardSaveDigestCall = 0x01DCFB77;
inline constexpr std::uintptr_t ComputeMemcardDigest = 0x006AEB00;
inline constexpr std::uintptr_t MemcardDataSize = 0x00559650;
inline constexpr std::uintptr_t LanguageTable = 0x00DABFE4;
inline constexpr std::uintptr_t RawLanguageLookup = 0x005718E0;
inline constexpr std::uintptr_t RawLanguageSlot = 0x01D991FC;
inline constexpr std::uintptr_t RawLanguageTarget = 0x01DEFE60;
// Native protected-code resolver may publish this thunk before or after ASI initialization,
// overwriting the slot. Its only reader is the jmp [RawLanguageSlot] operand below.
inline constexpr std::uintptr_t RawLanguageResolvedTarget = 0x004031A6;
inline constexpr std::uintptr_t RawLanguageJumpOperand = RawLanguageLookup + 3; // push ebx; jmp [slot]
inline constexpr std::uintptr_t GetLanguageString = 0x005864A0;
inline constexpr std::uintptr_t GarageCarsQueryCall = 0x005B61C4;
inline constexpr std::uintptr_t FEManagerSingleton = 0x00DAD0D4;
inline constexpr std::uintptr_t FindScreen = 0x00551B10;
inline constexpr std::uintptr_t InvokeScreenMethod = 0x0055AB80;
inline constexpr std::uintptr_t SetCarHeat = 0x005693D0;
inline constexpr std::uintptr_t GarageCarHeatCall = 0x005AA82B;
inline constexpr std::uintptr_t CarHeatVisibilityCall = 0x0057571F;
// Garage visibility refresh: push continuation, then JMP to the script dispatcher.
inline constexpr std::uintptr_t GarageHeatVisibilityJump = 0x01DB938E;

inline constexpr std::array<std::uintptr_t, 4> CarMenuPublishCalls = {0x0059F6ED, 0x0059F950, 0x005BBA87, 0x005B4CF4};
// Returns from customization, purchase confirmation/cancellation, and garage.
inline constexpr std::array<std::uintptr_t, 6> CarMenuReplaceCalls = {
    0x005A083D, 0x005A5607, 0x005A9EB3, 0x005AA03E, 0x005B5D47, 0x005BC1DC};
// Dealer list construction searches language tables directly, bypassing RawLanguageLookup.
inline constexpr std::array<std::uintptr_t, 7> CarListLanguageCalls = {
    0x005B5501, 0x005B566E, 0x005B56ED, 0x005B5838, 0x005B58B7, 0x005B59FF, 0x005B5A7E};
// Owned-car list builders use both raw lookup and direct language-table search.
// Only primary name lookups are intercepted; native missing-label fallbacks remain intact.
inline constexpr std::array<std::uintptr_t, 4> GarageListLanguageCalls = {
    0x005B6276, 0x005B6506, 0x005B66E2, 0x005B6D72};
inline constexpr std::array<std::uintptr_t, 3> GarageListTableLanguageCalls = {
    0x005B6897, 0x005B6A7A, 0x005B6B05};
// Dealer/garage detail names and the native purchase confirmation.
inline constexpr std::array<std::uintptr_t, 3> CarPresentationLanguageCalls = {
    0x005AA345, 0x005AA682, 0x005B4F3E};
// Dealer stock/pink-slip queries followed by garage list builders.
// Native purchase-capacity checks remain outside this scope.
inline constexpr std::array<std::uintptr_t, 8> CarQueryCalls = {
    0x005B50DA, 0x005B510B, 0x005B6454, 0x005B664D, 0x005B67A2, 0x005B6984, 0x005B6CDB, 0x005B6F46};
// Presentation only. DAL matching (including 5AA45Bh) keeps native label keys.
inline constexpr std::array<std::uintptr_t, 7> CarLabelCalls = {
    0x0058D435, 0x0058F73E, 0x005A119C, 0x005AA33F, 0x005AA67C, 0x005B4F38, 0x005B711A};
inline constexpr std::array<unsigned char, 6> CarIsUnlockedPrefix = {0xFF, 0x25, 0x24, 0x1B, 0xDA, 0x01};
inline constexpr std::array<unsigned char, 6> CreatePresetCarRecordPrefix = {0xFF, 0x25, 0x1C, 0xC5, 0xD9, 0x01};
inline constexpr std::array<unsigned char, 6> ConstructPresetRideAttribPrefix = {0xFF, 0x25, 0xA8, 0xB8, 0xD9, 0x01};
inline constexpr std::array<unsigned char, 7> GetCarCustomizationPrefix = {0x8A, 0x41, 0x14, 0x3C, 0x46, 0x76, 0x03};
inline constexpr std::array<unsigned char, 6> ConstructCarRidePrefix = {0xFF, 0x25, 0x78, 0x13, 0xDA, 0x01};
inline constexpr std::array<unsigned char, 7> DestroyCarRidePrefix = {0x56, 0x8B, 0x31, 0x85, 0xF6, 0x74, 0x10};
inline constexpr std::array<unsigned char, 7> LoadCarRidePresetPrefix = {0x6A, 0xFF, 0x68, 0x78, 0x80, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 9> ApplyCarRidePrefix = {
    0x51, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10, 0x85, 0xFF};
inline constexpr std::array<unsigned char, 6> SetCustomizationVehiclePrefix = {0xFF, 0x25, 0xEC, 0x0E, 0xDA, 0x01};
inline constexpr std::array<unsigned char, 7> PauseSelectionPrefix = {0x6A, 0xFF, 0x68, 0x17, 0xF2, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> SetMenuTreePrefix = {0x6A, 0xFF, 0x68, 0xF8, 0xBA, 0xB9, 0x00};
// The raw lookup pushes EBX before jumping through its protected-code slot.
inline constexpr std::array<unsigned char, 7> RawLanguagePrefix = {0x53, 0xFF, 0x25, 0xFC, 0x91, 0xD9, 0x01};
inline constexpr std::array<unsigned char, 25> RawLanguageResolvedPrefix = {
    0x9C, 0x8B, 0x1D, 0x28, 0xDE, 0xD9, 0x01, 0x51, 0x8B, 0x0D, 0x7D, 0x98, 0xDC,
    0x01, 0xD3, 0xCB, 0x59, 0x8B, 0x1B, 0x9D, 0xE9, 0x28, 0xE7, 0x16, 0x00};
inline constexpr std::array<unsigned char, 5> PlayerMinimapColorCallSignature = {0xE8, 0x1D, 0x6E, 0xF8, 0xFF};
inline constexpr std::array<unsigned char, 5> PlayerMinimapMarkerPrefix = {0x53, 0x56, 0x57, 0x8B, 0xF9};
inline constexpr std::array<unsigned char, 5> PlayerMinimapUpdateCallSignature = {0xE8, 0xA3, 0x5E, 0xFF, 0xFF};
inline constexpr std::array<unsigned char, 5> PoliceMinimapUpdateCallSignature = {0xE8, 0xCF, 0xBC, 0xFF, 0xFF};
inline constexpr std::array<unsigned char, 6> PoliceMinimapMarkersPrefix = {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8};
inline constexpr std::array<unsigned char, 9> AcquireMinimapMarkerPrefix = {
    0x56, 0x8B, 0xF1, 0xFF, 0x25, 0x44, 0x95, 0xD9, 0x01};
inline constexpr std::array<unsigned char, 7> PlaceMinimapMarkerPrefix = {0x83, 0xEC, 0x20, 0x8B, 0x44, 0x24, 0x24};
inline constexpr std::array<unsigned char, 8> MinimapVehicleCoordinatesPrefix = {
    0x83, 0xEC, 0x0C, 0x56, 0x8B, 0x74, 0x24, 0x1C};
inline constexpr std::array<unsigned char, 6> SetMarkerTexturePrefix = {0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0};
inline constexpr std::array<unsigned char, 9> MinimapPoliceFlashColorPrefix = {
    0x8B, 0x89, 0xD0, 0x00, 0x00, 0x00, 0x83, 0xF9, 0x02};
inline constexpr std::array<unsigned char, 8> SetObjectColorPrefix = {0x83, 0xEC, 0x10, 0x56, 0x8B, 0x74, 0x24, 0x18};
inline constexpr std::array<unsigned char, 5> UserProfileStagePrefix = {0xE9, 0xCB, 0x6E, 0xF3, 0xFF};
inline constexpr std::array<unsigned char, 7> CreateUserProfilePrefix = {0x6A, 0xFF, 0x68, 0x18, 0xA3, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 6> MemcardLoadPrefix = {0x53, 0x56, 0x8B, 0xF1, 0x33, 0xDB};
inline constexpr std::array<unsigned char, 11> MemcardDefaultsPrefix = {
    0x81, 0xC1, 0xC4, 0x00, 0x00, 0x00, 0xE9, 0xB5, 0xFC, 0xFF, 0xFF};
inline constexpr std::array<unsigned char, 7> ComputeMemcardDigestPrefix = {0x6A, 0xFF, 0x68, 0x3B, 0x93, 0xBA, 0x00};
inline constexpr std::array<unsigned char, 5> MemcardSaveDigestCallSignature = {0xE8, 0x84, 0xEF, 0x8D, 0xFE};
inline constexpr std::array<unsigned char, 6> MemcardDataSizeSignature = {0xB8, 0x00, 0xA8, 0x07, 0x00, 0xC3};
} // namespace address

namespace car_ui
{
inline constexpr unsigned CarsScreen = 0x28;
inline constexpr unsigned StatsScreen = 0x3F;
inline constexpr char HideHeatMeter[] = "HideHeatMeter";
inline constexpr char ResetBreadcrumbs[] = "ResetBreadCrumbs";
} // namespace car_ui

namespace profile
{
inline constexpr char UserDataTable[] = "UserData";
inline constexpr char KeyColumn[] = "UDKey";
inline constexpr char ValueColumn[] = "UDValue";
inline constexpr unsigned ActiveCarKey = 0x307D9226;
} // namespace profile

namespace memcard
{
inline constexpr std::uint32_t RootChunk = 0x59F2D89B; // bStringHash("MEMCARD_ROOT")
} // namespace memcard

namespace preset
{
inline constexpr unsigned VehicleClass = 0x4A97EC8F;
inline constexpr unsigned VehicleAttribute = 0xF833C06F;
inline constexpr unsigned PoliceCruiser = 0xA7768368; // presetride/player_cop_med
inline constexpr unsigned PoliceInterceptor = 0xAF7187BF; // presetride/player_cop_mus
inline constexpr unsigned PoliceSuv = 0xD0A29CDA; // presetride/player_cop_suv
// Despite its name, this native player preset references the Nissan GT-R model.
inline constexpr unsigned PoliceGtr = 0x529A5FB7; // presetride/player_cop_911
} // namespace preset

namespace police_vehicle
{
inline constexpr unsigned Cruiser = 0x1BB4725E; // pvehicle/player_cop_car_mid_05
inline constexpr unsigned Interceptor = 0x088EEE9D; // pvehicle/player_cop_car_mus_08
inline constexpr unsigned Suv = 0xC1733734; // pvehicle/player_cop_car_suv_04
inline constexpr unsigned Gtr = 0x92DBA446; // pvehicle/player_cop_car_911_tur_06, MODEL=NIS_GTR_R35_08
inline constexpr unsigned LegacyCruiser = 0x9C079FAD; // pvehicle/cop_car_mid_05
inline constexpr unsigned LegacyInterceptor = 0x0F33B374; // pvehicle/cop_car_mus_08
inline constexpr unsigned LegacySuv = 0xC77F6E3B; // pvehicle/cop_car_suv_04
inline constexpr unsigned LegacyGtr = 0xFB00D31A; // pvehicle/cop_car_gtr_08
inline constexpr unsigned Legacy911 = 0x1458A450; // pvehicle/cop_car_por_06
} // namespace police_vehicle

namespace minimap
{
inline constexpr unsigned VehicleMarkerTexture = 0xADA85247; // MINIMAP_ICON_CAR in HUDTEXRACE.BIN; 5CCDECh.
enum class Color : std::uint32_t
{
    Racer = 0xFFF29000, // Ordinary racer default, 5C26FDh.
    PursuedRacer = 0xFFB6FF00, // Lime #B6FF00, fully opaque.
    // Native palette from 5C6D01h/5CCD54h.
    Player = 0xFFD0FA0A,
    Police = 0xFFA00000,
    PoliceFlash = 0xFF0000FF,
    PoliceFlashPause = 0xFFCCCCCC
};

constexpr std::uint32_t GetPackedColor(Color color) noexcept
{
    return static_cast<std::uint32_t>(color);
}
} // namespace minimap

// Existing public names remain available to native consumers.
using address::LanguageTable;
using address::PauseSelection;
using address::PauseSelectionSlot;
using address::PreferredBase;
using address::PublishPauseList;
using address::SetMenuTree;
using address::TreeNodeVtable;

bool VerifyExecutable();
bool VerifyFileSha256(const wchar_t* path, const std::array<unsigned char, 32>& expected);
std::uintptr_t Rebase(std::uintptr_t preferredAddress);
bool IsReadable(const void* address, std::size_t size);
} // namespace NFSMODSDK::UC08
