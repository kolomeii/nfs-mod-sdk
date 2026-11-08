#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/Resource/Attrib.h>

namespace NFSMODSDK::UC08
{
// FEPlayerCarDB is named by the game's serialization/debug strings. Record
// and row field names in car_types.hpp are descriptive recovered layouts.
class FEPlayerCarDB
{
public:
    static constexpr unsigned Capacity = NFSMODSDK::UC08::layout::CarRecordCount;
    NFSMODSDK::UC08::CarRecord* GetRecords();
    NFSMODSDK::UC08::CarRecord* FindRecord(unsigned handle);
    NFSMODSDK::UC08::CarRecord* CreateStockRecord(unsigned vehicleKey, unsigned presetKey = 0);
    NFSMODSDK::UC08::CarRecord* CreateOwnedRecord(unsigned sourceHandle);
    NFSMODSDK::UC08::CarRecord* FindStockRecord(unsigned vehicleKey, unsigned presetKey = 0);
    NFSMODSDK::UC08::CarRecord* FindUnownedPresetRecord(unsigned vehicleKey, unsigned presetKey);
};
} // namespace NFSMODSDK::UC08
