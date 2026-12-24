#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>
#include <NFSMODSDK/Game.UC08/NativeClasses.h>

#include <NFSMODSDK/Core/Diagnostics.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuIds.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>


namespace NFSMODSDK::UC08
{

namespace
{
// The native owner used at 02C90156h contains one heap-allocated ride pointer;
// construction, loading and destruction stay with the game.
class CarRide final
{
public:
    CarRide()
    {
        functions::ConstructCarRide(this);
    }
    ~CarRide()
    {
        functions::DestroyCarRide(this);
    }
    CarRide(const CarRide&) = delete;
    CarRide& operator=(const CarRide&) = delete;
    void* Get() const
    {
        return m_ride;
    }

private:
    void* m_ride = nullptr;
};
static_assert(sizeof(CarRide) == sizeof(void*));
} // namespace

CarRecord* FEPlayerCarDB::GetRecords()
{
    return IsReadable(this, Capacity * sizeof(CarRecord)) ? reinterpret_cast<CarRecord*>(this) : nullptr;
}

CarRecord* FEPlayerCarDB::FindRecord(unsigned handle)
{
    auto* records = GetRecords();
    if (!records || handle == CarRecord::InvalidHandle)
    {
        return nullptr;
    }
    for (unsigned i = 0; i < Capacity; ++i)
    {
        if (records[i].handle == handle)
        {
            return &records[i];
        }
    }
    return nullptr;
}

CarRecord* FEPlayerCarDB::FindStockRecord(unsigned vehicleKey, unsigned presetKey)
{
    auto* records = GetRecords();
    if (!records)
    {
        return nullptr;
    }
    for (unsigned i = 0; i < Capacity; ++i)
    {
        if (records[i].IsStock() && records[i].vehicleKey == vehicleKey &&
            (!presetKey || records[i].presetKey == presetKey))
        {
            return &records[i];
        }
    }
    return nullptr;
}

CarRecord* FEPlayerCarDB::CreateOwnedRecord(unsigned sourceHandle)
{
    const auto* source = FindRecord(sourceHandle);
    const auto& contract = GetExecutableBindings();
    if (!source || source->IsOwned() || (!source->IsPresetTemplate() && !source->IsStock()) ||
        !VerifyOwnedCarConstructor(contract))
    {
        return nullptr;
    }
    const auto vehicleKey = source->vehicleKey;
    const auto create = BoundFunction(functions::CreateOwnedRecord, contract.createOwned);
    auto* record = create(this, sourceHandle);
    if (!IsReadable(record, sizeof(*record)) || FindRecord(record->handle) != record || !record->IsUsable() ||
        record->vehicleKey != vehicleKey)
    {
        NFSMODSDK::LogMessage(NFSMODSDK::LogLevel::Error, "Native owned-car creation failed: source=%08X.", sourceHandle);
        return nullptr;
    }
    return record;
}

CarRecord* FEPlayerCarDB::CreateStockRecord(unsigned vehicleKey, unsigned presetKey)
{
    if (!GetRecords())
    {
        return nullptr;
    }
    const auto& contract = GetExecutableBindings();
    if (contract.preflightCatalog && (!presetKey || !VerifyPresetConstructor(contract))) return nullptr;

    unsigned frontendKey = 0;
    if (!contract.preflightCatalog)
    {
        Attrib::Gen::pvehicle vehicle(vehicleKey);
        frontendKey = vehicle.GetFrontendKey();
        if (!frontendKey) return nullptr;

        Attrib::Gen::frontend frontend(frontendKey);
        if (!frontend.Has(layout::FrontendDataSize)) return nullptr;
    }
    if (presetKey)
    {
        Attrib::Gen::presetride ride(presetKey);
        if (!ride.Has(layout::PresetRideDataSize) || ride.GetVehicleKey() != vehicleKey)
        {
            return nullptr;
        }
        // Same preset constructor used by the native profile catalog at 529149h.
        // It initializes the preset reference and associated record data together.
        const auto create = BoundFunction(functions::CreatePresetRecord, contract.createPreset);
        auto* record = create(this, presetKey);
        if (!IsReadable(record, sizeof(*record)) || !record->IsValid() || record->IsOwned() ||
            record->vehicleKey != vehicleKey || record->presetKey != presetKey || (contract.preflightCatalog && !record->frontendKey))
        {
            // Resolve the record from the collection before publishing its handle.
            record = FindUnownedPresetRecord(vehicleKey, presetKey);
        }
        if (record)
        {
            record->InitializeCareerPresetTemplate();
        }
        else
        {
            NFSMODSDK::LogMessage(NFSMODSDK::LogLevel::Error, "Native preset creation produced no matching record: vehicle=%08X, preset=%08X.",
                            vehicleKey, presetKey);
        }
        return record;
    }
    auto* record = functions::AllocateRecord(this);
    if (!IsReadable(record, sizeof(*record)) || !record->IsValid())
    {
        return nullptr;
    }
    record->frontendKey = frontendKey;
    record->vehicleKey = vehicleKey;
    functions::InitializeRecord(record);
    return record;
}

CarRecord* FEPlayerCarDB::FindUnownedPresetRecord(unsigned vehicleKey, unsigned presetKey)
{
    auto* records = GetRecords();
    if (!records || !presetKey)
    {
        return nullptr;
    }
    CarRecord* legacy = nullptr;
    for (unsigned i = 0; i < Capacity; ++i)
    {
        if (records[i].IsValid() && !records[i].IsOwned() && records[i].vehicleKey == vehicleKey &&
            records[i].presetKey == presetKey)
        {
            if (records[i].IsPresetTemplate())
            {
                return &records[i];
            }
            if (!legacy)
            {
                legacy = &records[i];
            }
        }
    }
    return legacy;
}

bool CarRecord::IsValid() const
{
    return handle != InvalidHandle;
}

bool CarRecord::IsOwned() const
{
    return IsValid() && (flags & OwnedFlag);
}

bool CarRecord::IsUsable() const
{
    return IsOwned() && (flags & AllRegions) && frontendKey && vehicleKey &&
           customization <= layout::MaxCustomizationIndex;
}

bool CarRecord::IsDriveable() const
{
    return IsUsable() && !(flags & UnavailableFlag);
}

bool CarRecord::IsStock() const
{
    return IsValid() && !(flags & NonStockFlags);
}

bool CarRecord::IsPresetTemplate() const
{
    return IsValid() && !IsOwned() && (flags & PresetTemplateFlags);
}

void CarRecord::InitializeCareerPresetTemplate()
{
    // Native profile initialization after CreatePresetRecord, filter=career:
    // assign the template kind, then enable all native region masks.
    flags = CareerPresetFlag | AllRegions;
}

bool CarRecord::ReplaceOwnedPreset(unsigned newVehicleKey, unsigned newPresetKey)
{
    if (!IsOwned() || !newVehicleKey || !newPresetKey)
    {
        return false;
    }
    // Migration runs only from the frontend callback, on the current profile.
    auto* profile = Database::UserProfile::GetInstance();
    if (!profile || profile->GetCarDB()->FindRecord(handle) != this)
    {
        return false;
    }
    if (!MatchesBytes(address::GetCarCustomization, address::GetCarCustomizationPrefix) ||
        !MatchesBytes(address::ConstructCarRide, address::ConstructCarRidePrefix) ||
        !MatchesBytes(address::DestroyCarRide, address::DestroyCarRidePrefix) ||
        !MatchesBytes(address::LoadCarRidePreset, address::LoadCarRidePresetPrefix) ||
        !MatchesBytes(address::ApplyCarRide, address::ApplyCarRidePrefix) ||
        !MatchesBytes(address::SetCustomizationVehicle, address::SetCustomizationVehiclePrefix))
    {
        NFSMODSDK::LogMessage(NFSMODSDK::LogLevel::Error, "Owned police preset migration signature conflict; record %08X preserved.", handle);
        return false;
    }
    Attrib::Gen::presetride preset(newPresetKey);
    if (!preset.Has(layout::PresetRideDataSize) || preset.GetVehicleKey() != newVehicleKey)
    {
        return false;
    }
    Attrib::Gen::pvehicle vehicle(newVehicleKey);
    const auto newFrontendKey = vehicle.GetFrontendKey();
    Attrib::Gen::frontend front(newFrontendKey);
    if (!newFrontendKey || !front.Has(layout::FrontendDataSize))
    {
        return false;
    }
    auto* customization = functions::GetCarCustomization(this);
    if (!IsReadable(customization, layout::CarCustomizationSize) ||
        ReadMemory<unsigned>(Field<unsigned>(customization, layout::CarCustomizationVehicle)) != vehicleKey)
    {
        return false;
    }
    CarRide ride;
    if (!IsReadable(ride.Get(), layout::CarRideRequiredSize))
    {
        return false;
    }
    // Reproduce the preset branch of native owned-car creation (02C9019Ah..26Eh).
    // Keep the original handle, ownership, customization index and career index.
    // Applying the new preset also replaces model-specific parts for Porsche -> GT-R.
    functions::LoadCarRidePreset(ride.Get(), newPresetKey);
    functions::ApplyCarRide(customization, ride.Get());
    functions::SetCustomizationVehicle(customization, newVehicleKey);
    frontendKey = newFrontendKey;
    vehicleKey = newVehicleKey;
    presetKey = newPresetKey;
    return true;
}

void CarRecord::SetStockVisible(bool visible)
{
    if (visible)
    {
        flags |= StockFlag;
    }
    else
    {
        flags &= ~StockFlag;
    }
}

CarRow CarRecord::GetStockRow() const
{
    CarRow row{};
    const auto& contract = GetExecutableBindings();
    row.label = BoundFunction(functions::CarLabel, contract.carLabel)(this);
    const auto frontend = BoundFunction(functions::CarFrontend, contract.carFrontend)(this);
    const auto manufacturer = BoundFunction(functions::FrontendManufacturer, contract.manufacturer)(frontend);
    row.manufacturer = BoundFunction(functions::ManufacturerLabel, contract.manufacturerLabel)(manufacturer, 0);
    row.unlock = BoundFunction(functions::CarUnlock, contract.carUnlock)(this, frontend);
    Attrib::Gen::frontend front(frontendKey);
    row.price = front.GetPrice();
    row.handle = handle;
    row.field1c = menu::StockRowType;
    // Category/region belongs to the caller's list, not to the record.
    return row;
}

bool CarVector::IsValid() const
{
    const auto first = reinterpret_cast<std::uintptr_t>(begin);
    const auto last = reinterpret_cast<std::uintptr_t>(end);
    const auto limit = reinterpret_cast<std::uintptr_t>(capacity);
    return first <= last && last <= limit && (last - first) % sizeof(CarRow) == 0 &&
           (limit - first) % sizeof(CarRow) == 0 && last - first <= layout::CarRecordCount * sizeof(CarRow) &&
           limit - first <= layout::MaxCarVectorCapacity * sizeof(CarRow) &&
           (first ? IsReadable(begin, limit - first) : !last && !limit);
}

bool CarVector::ContainsHandle(unsigned handle) const
{
    for (auto* row = begin; row != end; ++row)
    {
        if (row->handle == handle)
        {
            return true;
        }
    }
    return false;
}

unsigned CarVector::GetCount() const
{
    return begin ? static_cast<unsigned>(end - begin) : 0;
}

void CarVector::Append(const CarRow& row)
{
    BoundFunction(functions::AppendRow, GetExecutableBindings().appendRow)(this, &row);
}

std::uintptr_t DALVehicleCommands::GetStockCars::GetVtable()
{
    return Rebase(GetExecutableBindings().stockQuery);
}

std::uintptr_t DALVehicleCommands::GetPinkSlipCars::GetVtable()
{
    return Rebase(GetExecutableBindings().pinkSlipQuery);
}

std::uintptr_t DALVehicleCommands::GetCustomizableCars::GetVtable()
{
    return Rebase(GetExecutableBindings().ownedQuery);
}

DALVehicleCommands::CarQuery::Kind DALVehicleCommands::CarQuery::GetKind() const
{
    if (vtable == GetStockCars::GetVtable())
    {
        return Kind::Stock;
    }
    if (vtable == GetPinkSlipCars::GetVtable())
    {
        return Kind::PinkSlip;
    }
    if (vtable == GetCustomizableCars::GetVtable())
    {
        return Kind::Customizable;
    }
    return Kind::Other;
}
} // namespace NFSMODSDK::UC08
