#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/Career/UserProfile.h>

namespace NFSMODSDK::UC08
{
namespace DALVehicleCommands
{
// Shared recovered prefix, not an asserted original base-class name.
struct CarQuery
{
    enum class Kind
    {
        Other,
        Stock,
        PinkSlip,
        Customizable
    };
    std::uintptr_t vtable;
    unsigned field4;
    NFSMODSDK::UC08::CarVector rows;
    Kind GetKind() const;
};
struct GetStockCars : CarQuery
{
    static std::uintptr_t GetVtable();
};
struct GetPinkSlipCars : CarQuery
{
    static std::uintptr_t GetVtable();
};
struct GetCustomizableCars : CarQuery
{
    static std::uintptr_t GetVtable();
    unsigned category, vehicleKey, flags, minimumTier;
    bool exactTier, field29;
};
static_assert(offsetof(CarQuery, rows) == NFSMODSDK::UC08::layout::CarQueryRows);
static_assert(sizeof(CarQuery) == NFSMODSDK::UC08::layout::CarQueryFilterOffset);
static_assert(sizeof(GetCustomizableCars) == NFSMODSDK::UC08::layout::CustomizableCarsQuerySize);
} // namespace DALVehicleCommands
class DALManager
{
public:
    static DALManager* GetInstance();
    std::uintptr_t Execute(void* query, unsigned index);
    unsigned GetInt(unsigned command, int a = -1, int b = -1, int c = -1);
    unsigned GetActiveCarHandle();
    // A preferred usable car replaces the current selection; otherwise only an unusable one is repaired.
    void RestoreActiveCar(unsigned preferredHandle = NFSMODSDK::UC08::CarRecord::InvalidHandle);
};
} // namespace NFSMODSDK::UC08
