#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::cars
{
// Primary tables. These entries are stock object operations, not installed hooks.
inline constexpr std::uintptr_t CarsManagerVtable = 0x00BF1C2C;
// The ride builder reads cartuning[0] through Attrib::Instance, then tail-calls Collection.
inline constexpr std::uintptr_t ReadRideTuning = 0x006E1F6F;
inline constexpr std::uintptr_t InstanceGetData = 0x004649B0;
inline constexpr std::uintptr_t CollectionDataJump = 0x004649B6;
inline constexpr std::uintptr_t CollectionGetData = 0x00464680;
inline constexpr std::array<unsigned char, 15> CollectionGetDataPrefix = {
    0x8B, 0x54, 0x24, 0x04, 0x8D, 0x44, 0x24, 0x04, 0x50, 0x52, 0xE8, 0x41, 0xF0, 0xFF, 0xFF};
inline constexpr std::size_t DestroySlot = 0x00;
inline constexpr std::size_t InitializeSlot = 0x34;
inline constexpr std::size_t SelectionSlot = 0x98;
inline constexpr std::uintptr_t DestroyCars = 0x00585D60;
inline constexpr std::uintptr_t InitializeCars = 0x00575A30;
inline constexpr std::uintptr_t SelectCars = 0x0059F840;
inline constexpr std::uintptr_t CarsManagerSingleton = 0x00D9A49C;

inline constexpr std::uintptr_t MyCarsManagerVtable = 0x00BF204C;
inline constexpr std::size_t DialogResultSlot = 0x44;
inline constexpr std::size_t SellSlot = 0xB8;
inline constexpr std::uintptr_t InitializeMyCars = 0x005BBC70;
inline constexpr std::uintptr_t GarageDialogResult = 0x005BBEF0;
// FEMyCars::Select (DC, career garage), after confirmation of the selected handle.
inline constexpr std::uintptr_t DriveCarCall = 0x005B5C78;
inline constexpr std::uintptr_t SetActiveCar = 0x005195A0;
inline constexpr std::array<unsigned char, 6> SetActiveCarPrefix = {0x80,0x79,0x49,0x00,0x74,0x0E};
inline constexpr std::uintptr_t SellGarage = 0x00575EE0;
inline constexpr std::uintptr_t BuildGarageCall = 0x005BBCCC;
inline constexpr std::uintptr_t BuildGarage = 0x005B6120;
inline constexpr std::uintptr_t CanSellForCash = 0x00567BC0;
// SetGarageControls also queries the sale label when hiding controls after a discard.
// The selected row can still hold a handle that has already left the database.
inline constexpr std::array<std::uintptr_t, 3> CanSellForCashCalls = {0x005AA9CB, 0x00575F59, 0x00576246};
// State 5 discards the car without going through the career money command.
inline constexpr std::uintptr_t DiscardSelectCall = 0x005BBFFC;
inline constexpr std::uintptr_t DiscardActivateCall = 0x005BC00A;
inline constexpr std::uintptr_t DiscardRefreshCall = 0x005BC08C;
inline constexpr std::uintptr_t SelectGarageRow = 0x005B60C0;
inline constexpr std::uintptr_t ActivateGarageRow = 0x005A06E0;
inline constexpr std::uintptr_t RefreshGarage = 0x00587020;
inline constexpr std::uintptr_t SetGarageControls = 0x00576130;
inline constexpr std::uintptr_t ProcessFrontendTransitions = 0x0057E860;
inline constexpr std::uintptr_t DestroyMenuTree = 0x00652910;
inline constexpr std::uintptr_t InvokeScreenStringMethod = 0x0054F3B0;
inline constexpr std::uintptr_t RefreshMenuScreen = 0x005613A0;
inline constexpr std::size_t RemovalDisabled = 0x7C;
inline constexpr unsigned DiscardState = 5;
inline constexpr unsigned ButtonArgumentCount = 2;
inline constexpr char RemovalHelpButton[] = "X";
inline constexpr char RemoveLabel[] = "~CUST_MYCARS_REMOVE";
inline constexpr std::array<unsigned char, 7> BuildTreePrefix = {0x6A, 0xFF, 0x68, 0x38, 0xE5, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 6> DestroyTreePrefix = {0x56, 0x8B, 0xF1, 0x8B, 0x06, 0x3B};
inline constexpr std::array<unsigned char, 6> RefreshMenuPrefix = {0x6A, 0x00, 0x6A, 0x00, 0x68, 0x54};
inline constexpr std::array<unsigned char, 6> ControlsPrefix = {0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x47};
inline constexpr std::array<unsigned char, 6> TransitionPrefix = {0x53, 0x56, 0x8B, 0xF1, 0x33, 0xDB};

inline constexpr std::uintptr_t RemoveCarCommandVtable = 0x00BE6E08;
inline constexpr std::size_t ExecuteSlot = 0x08;
inline constexpr std::uintptr_t ExecuteRemoveCustomizableCar = 0x0052E010;

// DAL stock and garage queries. The vector receiver begins at query +8.
inline constexpr std::uintptr_t StockQueryVtable = 0x00BE7418;
inline constexpr std::uintptr_t PinkSlipQueryVtable = 0x00BE7394;
inline constexpr std::uintptr_t OwnedQueryVtable = 0x00BE73A4;
inline constexpr std::uintptr_t DalManagerInstance = 0x00D2A178;
inline constexpr std::uintptr_t GetDalInt = 0x00519540;
inline constexpr std::uintptr_t ExecuteQuery = 0x00519850;
inline constexpr std::uintptr_t GarageQueryCall = 0x005B6154;
inline constexpr std::array<std::uintptr_t, 8> CatalogQueryCalls = {
    0x005B506A, 0x005B509B, 0x005B63E4, 0x005B65DD, 0x005B6732, 0x005B6914, 0x005B6C6B, 0x005B6ED6};
inline constexpr std::array<std::uintptr_t, 2> GarageOwnedCountQueries = {0x005BC02E, 0x005BC40A};
inline constexpr std::uintptr_t ReplaceMenuTree = 0x0056F830;
inline constexpr std::array<std::uintptr_t, 4> PublishCalls = {0x0059F7ED, 0x0059FA50, 0x005BBA67, 0x005B4C84};
inline constexpr std::array<std::uintptr_t, 6> ReplaceCalls = {
    0x005A093D, 0x005A5757, 0x005AA003, 0x005AA18E, 0x005B5CD7, 0x005BC1BC};

// Frontend language and garage presentation. Call sites are display-only;
// the DAL's original model hashes remain intact for vehicle matching.
inline constexpr std::uintptr_t LanguageTable = 0x00D98264;
inline constexpr std::uintptr_t FindLanguageString = 0x005510B0;
inline constexpr std::uintptr_t RawLanguageLookup = 0x00571B80;
inline constexpr std::uintptr_t GetLanguageString = 0x00586630;
// The raw language node iterator passes (hash, languageNode) to the cdecl table lookup.
inline constexpr std::uintptr_t RawLanguageTableCall = 0x00563675;
inline constexpr std::array<std::uintptr_t, 10> ListLanguageCalls = {
    0x005B5491, 0x005B55FE, 0x005B567D, 0x005B57C8, 0x005B5847, 0x005B598F, 0x005B5A0E,
    0x005B6827, 0x005B6A0A, 0x005B6A95};
inline constexpr std::array<std::uintptr_t, 4> GarageRawLanguageCalls = {
    0x005B6206, 0x005B6496, 0x005B6672, 0x005B6D02};
inline constexpr std::array<std::uintptr_t, 4> PresentationLabelCalls = {
    0x005B4EC8, 0x005AA48F, 0x005AA7CC, 0x005B70AD};
inline constexpr std::size_t LabelToTextCall = 6; // call rel32, push eax, call rel32.

inline constexpr std::uintptr_t FEManagerSingleton = 0x00D99354;
inline constexpr std::uintptr_t FindScreen = 0x00551DC0;
inline constexpr std::uintptr_t InvokeScreenMethod = 0x0055ADE0;
inline constexpr std::uintptr_t SetCarHeat = 0x00569600;
inline constexpr std::uintptr_t SetCarStrikes = 0x005696E0;
inline constexpr std::uintptr_t GarageHeatUpdate = 0x005AA97B;
inline constexpr std::uintptr_t GarageStrikesUpdate = 0x005AA966;
inline constexpr std::array<std::uintptr_t, 2> HeatVisibilityCalls = {0x005759CF, 0x005761D1};
inline constexpr std::uintptr_t StrikesVisibilityCall = 0x005761F3;
inline constexpr std::array<unsigned char, 6> InvokeScreenMethodPrefix = {0x81, 0xEC, 0x08, 0x02, 0x00, 0x00};

// Row-building calls recovered in the stock query (52F660h..52F785h).
inline constexpr std::uintptr_t CarLabel = 0x005299A0;
inline constexpr std::uintptr_t CarFrontend = 0x0051DA80;
inline constexpr std::uintptr_t FrontendManufacturer = 0x0051DCA0;
inline constexpr std::uintptr_t ManufacturerLabel = 0x00518550;
inline constexpr std::uintptr_t CarUnlock = 0x0051DB60;
inline constexpr std::uintptr_t ConstructFrontend = 0x0051CC00;
inline constexpr std::uintptr_t AppendRow = 0x0052F570;

inline constexpr std::array<unsigned char, 6> GetDalIntPrefix = {0x80, 0x79, 0x49, 0x00, 0x74, 0x11};
inline constexpr std::array<unsigned char, 7> ExecuteQueryPrefix = {0x8B, 0x54, 0x24, 0x08, 0x83, 0xFA, 0xFF};
inline constexpr std::array<unsigned char, 7> ReplaceMenuTreePrefix = {0x56, 0x8B, 0xF1, 0x8D, 0x8E, 0x98, 0x00};
inline constexpr std::array<unsigned char, 7> CarLabelPrefix = {0x83, 0xEC, 0x10, 0x56, 0x57, 0x8B, 0xF9};
inline constexpr std::array<unsigned char, 7> CarFrontendPrefix = {0x6A, 0xFF, 0x68, 0xE8, 0x97, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> FrontendManufacturerPrefix = {0x6A, 0xFF, 0x68, 0x88, 0x50, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> ManufacturerLabelPrefix = {0x81, 0xEC, 0x84, 0x00, 0x00, 0x00, 0xA1};
inline constexpr std::array<unsigned char, 7> CarUnlockPrefix = {0x6A, 0xFF, 0x68, 0x1B, 0x98, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 7> ConstructFrontendPrefix = {0x6A, 0xFF, 0x68, 0x98, 0x60, 0xB9, 0x00};
inline constexpr std::array<unsigned char, 8> AppendRowPrefix = {0x8B, 0x41, 0x04, 0x3B, 0x41, 0x08, 0x73, 0x3D};
}
