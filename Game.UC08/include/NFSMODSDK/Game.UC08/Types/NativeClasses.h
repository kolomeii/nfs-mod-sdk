#pragma once

#include <NFSMODSDK/Game.UC08/Types/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Types/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Types/RaceType.h>
#include <cstdint>

namespace NFSMODSDK::UC08
{
// Partial native views. Only recovered fields/methods are exposed; these are
// not complete game object definitions. Controller/profile objects are game-owned;
// only the recovered 16-byte Attrib instances are constructed on our stack.
// Global class names are confirmed by the executable's RTTI.
class FEObject
{
public:
    void SetColor(std::uint32_t color);
};

class FEUserProfileInitStage
{
public:
    std::uintptr_t Initialize();
};

namespace FE
{
class FEMainMenu;
}

namespace Attrib
{
class Instance
{
public:
    ~Instance();
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    bool Has(std::size_t bytes) const;

protected:
    Instance(std::uintptr_t constructor, unsigned key);
    explicit Instance(const void* collection);
    static const void* FindCollection(unsigned classKey, unsigned key);
    const void* GetAttribute(unsigned key, std::size_t bytes, unsigned index = 0) const;
    void* m_collection = nullptr;
    unsigned char* m_data = nullptr;
    unsigned m_words[2]{};
};
namespace Gen
{
class gameplay final : public Instance
{
public:
    explicit gameplay(unsigned key);
    NFSMODSDK::UC08::RaceType GetEventType() const;
};
class presetride final : public Instance
{
public:
    explicit presetride(unsigned key);
    unsigned GetVehicleKey() const;
};
class pvehicle final : public Instance
{
public:
    explicit pvehicle(unsigned key);
    unsigned GetFrontendKey() const;
};
class frontend final : public Instance
{
public:
    explicit frontend(unsigned key);
    unsigned GetPrice() const;
};
} // namespace Gen
static_assert(sizeof(Instance) == NFSMODSDK::UC08::layout::AttribInstanceSize);
static_assert(sizeof(Gen::gameplay) == NFSMODSDK::UC08::layout::AttribInstanceSize);
static_assert(sizeof(Gen::pvehicle) == NFSMODSDK::UC08::layout::AttribInstanceSize);
static_assert(sizeof(Gen::frontend) == NFSMODSDK::UC08::layout::AttribInstanceSize);
static_assert(sizeof(Gen::presetride) == NFSMODSDK::UC08::layout::AttribInstanceSize);
} // namespace Attrib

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
namespace Database
{
class UserProfile
{
public:
    static UserProfile* GetInstance();
    FEPlayerCarDB* GetCarDB();
    // Persistent career selection; independent of DAL's temporary showroom override.
    unsigned GetActiveCar();
    unsigned RepairActiveCar(unsigned preferredHandle = NFSMODSDK::UC08::CarRecord::InvalidHandle);
};
} // namespace Database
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
class FECarsStateManager
{
public:
    static FECarsStateManager* GetInstance();
    std::uintptr_t Initialize();
    std::uintptr_t Destroy(unsigned flags);
    std::uintptr_t Select(unsigned id, unsigned a, unsigned b);
};
class FECarLotStateManager
{
public:
    std::uintptr_t Initialize();
    std::uintptr_t Select(unsigned id, unsigned a, unsigned b);
};
class FEMyCarsStateManager
{
public:
    bool IsOwnedGarage() const;
    unsigned GetSelectedCarHandle() const;
    bool IsRemovalConfirmation() const;
    void Sell();
    std::uintptr_t OnDialogResult(unsigned result);
    std::uintptr_t Initialize();
    std::uintptr_t Select(unsigned id, unsigned a, unsigned b);
    std::uintptr_t SelectRow(unsigned index);
    std::uintptr_t ActivateRow(unsigned index);
    std::uintptr_t Refresh(unsigned result, unsigned visible);
    void ReturnToCarsMenu(void (*publish)(FE::FEMainMenu&, NFSMODSDK::UC08::TreeLink&));
};
namespace FE
{
class FECars
{
public:
    void SetHeat(float heat);
    void HideHeatMeter();
};
class FEPauseStateManager
{
public:
    unsigned GetTreeId() const;
};
class FEExpandingTreeLevel
{
public:
    NFSMODSDK::UC08::TreeLink* GetRows();
};
class FEMainMenu
{
public:
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
#endif
    using PublishMethod = std::uintptr_t(__thiscall*)(void*, NFSMODSDK::UC08::TreeLink*, unsigned);
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
    std::uintptr_t SetTree(NFSMODSDK::UC08::TreeLink* list, unsigned flag);
    std::uintptr_t ReplaceTree(NFSMODSDK::UC08::TreeLink* list, unsigned flag);
    FEExpandingTreeLevel* GetCurrentLevel();
    NFSMODSDK::UC08::TreeLink* GetCurrentRows();
};
} // namespace FE
// Layout helpers; the game's original names for these containers are unknown.
bool IsValidMenuTree(TreeLink* list);
TreeNode* FindTreeNode(TreeLink* list, unsigned id);

namespace EA::Memcard
{
// Partial view; RTTI identifies MemcardSaveGame. The game owns its buffers.
class MemcardSaveGame
{
public:
    void Load();
    void ResetData();
    bool CanResetData() const;
    bool ShouldLoad() const;
    bool IsLoadSuccessful() const;
    const void* GetData() const;
};
} // namespace EA::Memcard
} // namespace NFSMODSDK::UC08
