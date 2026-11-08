#pragma once

#include <cstddef>

namespace NFSMODSDK::UC08::layout
{
inline constexpr std::size_t MinimapPlayerMarker = 0x90;
inline constexpr std::size_t AttribInstanceSize = 0x10;
inline constexpr std::size_t PresetRideDataSize = 0x24;
inline constexpr std::size_t AttribRefSize = 0x0C;
inline constexpr std::size_t VehicleFrontendKey = 0x0C;
inline constexpr std::size_t FrontendPrice = 0x10;
inline constexpr std::size_t FrontendDataSize = 0x18;
inline constexpr std::size_t ProfileCarDB = 0x08;
inline constexpr std::size_t DatabaseConnection = 0x04;
inline constexpr std::size_t SelectedCarHandle = 0x10;
inline constexpr std::size_t DALTemporarySelection = 0x49;
inline constexpr unsigned MaxCustomizationIndex = 0x46;
inline constexpr std::size_t MemcardData = 0x04;
inline constexpr std::size_t MemcardSkipLoad = 0xBC;
inline constexpr std::size_t MemcardLoadComplete = 0xBE;
inline constexpr std::size_t MemcardSuppressDefaults = 0x60;
inline constexpr std::size_t MemcardDataSize = 0x7A800;
inline constexpr std::size_t MemcardDigestSize = 0x10;
inline constexpr std::size_t MemcardRoot = 0x1C0;
inline constexpr std::size_t MemcardChunkHeader = 0x0C;
inline constexpr std::size_t MemcardChunkSize = 0x04;
inline constexpr std::size_t MemcardChunkContainer = 0x08;
inline constexpr std::size_t MemcardAlignment = 0x10;
inline constexpr unsigned CarRecordCount = 330;
inline constexpr std::size_t CarRecordSize = 0x1C;
inline constexpr std::size_t CarCustomizationSize = 0xA8C;
inline constexpr std::size_t CarCustomizationVehicle = 0xA68;
inline constexpr std::size_t CarRideRequiredSize = 0x179C; // Highest field read by ApplyCarRide, not sizeof(RideInfo).
inline constexpr std::size_t CarRowSize = 0x24;
inline constexpr std::size_t CarQueryRows = 0x08;
inline constexpr std::size_t CarQueryFilterOffset = 0x18;
inline constexpr std::size_t CustomizableCarsQuerySize = 0x2C;
inline constexpr std::size_t MyCarsMode = 0x08;
inline constexpr unsigned OwnedGarageMode = 0;
inline constexpr std::size_t GarageSellSlot = 0xB8;
inline constexpr std::size_t GarageDialogResultSlot = 0x44;
inline constexpr std::size_t DALCommandExecuteSlot = 0x08;
inline constexpr std::size_t GarageRows = 0x58;
inline constexpr std::size_t GarageSelectedIndex = 0x80;
inline constexpr std::size_t GarageDialogState = 0x04;
inline constexpr unsigned FirstGarageRemovalState = 3;
inline constexpr unsigned LastGarageRemovalState = 5;
inline constexpr std::size_t DALCommandHandle = 0x08;
inline constexpr std::size_t FrontendTransitionState = 0x18;
inline constexpr std::size_t FrontendCancelParent = 0x25;
inline constexpr std::size_t FrontendParent = 0x30;
inline constexpr std::size_t FrontendTransitionTarget = 0x38;
inline constexpr std::size_t CarsMenuRestored = 0x49;
inline constexpr unsigned FrontendReturnToParent = 4;
inline constexpr unsigned MaxCarVectorCapacity = 1024;
inline constexpr std::size_t PauseTreeId = 0x54;
inline constexpr std::size_t MenuLevels = 0x98;
inline constexpr std::size_t TreeLevelLink = 0x04;
inline constexpr std::size_t TreeLevelRows = 0x0C;
inline constexpr std::size_t TreeNodeSize = 0x2C;
inline constexpr std::size_t TreeNodeLink = 0x04;
inline constexpr std::size_t TreeNodeItemId = 0x18;
inline constexpr std::size_t TreeNodeLabel = 0x20;
inline constexpr unsigned MaxTreeNodes = 256;
inline constexpr std::size_t InitializeSlot = 0x34;
inline constexpr std::size_t SelectionSlot = 0x98;
inline constexpr std::size_t LanguageContainerIndex = 1;
inline constexpr std::size_t LanguageCharacterMap = 0x0C;
inline constexpr std::size_t CharacterMapHeader = 0x04;
inline constexpr unsigned CharacterMapCount = 256;
} // namespace NFSMODSDK::UC08::layout
