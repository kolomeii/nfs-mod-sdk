#include <NFSMODSDK/Game.MW05/Career/FECareerRecord.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CarAppearance.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CustomizationRecord.h>
#include <NFSMODSDK/Game.MW05/Career/CarRecordAbi.h>
#include <NFSMODSDK/Game.MW05/Career/PlayerCarDatabase.h>
#include <NFSMODSDK/Game.MW05/Frontend/FrontendDatabase.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CarModelAttributes.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CarCustomization.h>
#include <NFSMODSDK/Game.MW05/Vehicle/PvehicleAttributes.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CarTypeDatabase.h>

#include <array>
#include <cstring>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
std::size_t PlayerCarDatabase::GetCapacity()
{
    return MW05::layout::FEPlayerCarRecordCount;
}

namespace
{
using CarRecordLayout = MW05::abi::CarRecord;
using CreateCareerCarFn = void*(NFSMOD_THISCALL*)(void*, std::uint32_t);
using CaptureCarStableFn = void(NFSMOD_THISCALL*)(void*);
constexpr std::uint32_t kUnusedCarRecord = MW05::car_record::InvalidKey;
// Native prize-car creation at 0x005A427A adds this to the career flags.
// It survives hiding the career bit and must not change record ownership.
} // namespace

std::uint32_t CarRecord::GetKey() const
{
    return MW05::GetField<std::uint32_t>(m_record, MW05::layout::FECarRecordKey);
}

bool CarRecord::CanReadKey() const
{
    return GameMemory::IsReadable(m_record, MW05::layout::FECarRecordKey + sizeof(std::uint32_t));
}

bool CarRecord::MatchesModel(std::uint32_t ecar, std::uint32_t pvehicle) const
{
    return MW05::GetField<std::uint32_t>(m_record, MW05::layout::FECarRecordIdentityA) == ecar && MW05::GetField<
               std::uint32_t>(m_record, MW05::layout::FECarRecordIdentityB) == pvehicle;
}

bool CarRecord::HasCareerVisibility() const
{
    return (MW05::GetField<std::uint32_t>(m_record, MW05::layout::FECarRecordFilterBits) &
            CarRecordLayout::CareerRecordBit) != 0;
}

bool CarRecord::IsCareerVehicle() const
{
    if (!GameMemory::IsReadable(m_record, MW05::layout::FECarRecordFilterBits + sizeof(std::uint32_t)))
    {
        return false;
    }
    const std::uint32_t filter = MW05::GetField<const std::uint32_t>(m_record, MW05::layout::FECarRecordFilterBits);
    const std::uint32_t subtype = filter & (CarRecordLayout::RecordSubtypeMask & ~CarRecordLayout::PrizeRecordBit);
    return (filter & CarRecordLayout::RecordCategoryMask) != 0 && (
               subtype == CarRecordLayout::CareerRecordBit || subtype == 0u);
}

bool CarRecord::SetCareerVisibility(bool visible) const
{
    if (!m_writable)
    {
        return false;
    }
    auto& filter = MW05::GetField<std::uint32_t>(m_writable, MW05::layout::FECarRecordFilterBits);
    if (visible)
    {
        filter |= CarRecordLayout::CareerRecordBit;
    }
    else
    {
        filter &= ~CarRecordLayout::CareerRecordBit;
    }
    return true;
}

PlayerCarDatabase::PlayerCarDatabase(native::PlayerCarDatabase* database) :
    database(database)
{
}

bool PlayerCarDatabase::CanCreateCareerCar()
{
    return GameMemory::MatchesCode(
        MW05::address::function::CreateNewCareerCar,
        CarRecordLayout::CreateCareerCarSignature
    );
}

bool PlayerCarDatabase::IsValid() const
{
    return GameMemory::IsReadable(database, MW05::layout::FEPlayerCarDatabaseSize);
}

bool PlayerCarDatabase::ReadCar(std::uint32_t key, CarRecordSnapshot& car) const
{
    car = {};
    if (!IsValid())
    {
        return false;
    }
    const auto* record = FindCarRecordByKey(key);
    if (!record)
    {
        return false;
    }
    car.key = key;
    car.frontendKey = MW05::GetField<std::uint32_t>(record, MW05::layout::FECarRecordIdentityA);
    car.vehicleKey = MW05::GetField<std::uint32_t>(record, MW05::layout::FECarRecordIdentityB);
    car.filterBits = MW05::GetField<std::uint32_t>(record, MW05::layout::FECarRecordFilterBits);
    car.customizationHandle = MW05::GetField<std::uint8_t>(record, CarRecordLayout::CustomizationHandle);
    car.careerHandle = MW05::GetField<std::uint8_t>(record, CarRecordLayout::CareerHandle);
    return true;
}

bool PlayerCarDatabase::EnumerateCars(std::vector<CarRecordSnapshot>& cars, CarRecordFilter filter) const
{
    cars.clear();
    if (!IsValid())
    {
        return false;
    }
    for (std::size_t i = 0; i < GetCapacity(); ++i)
    {
        const auto* record = GetCarRecord(i);
        if (!IsCarRecordUsed(i) || (filter != CarRecordFilter::All && !IsCareerVehicleRecord(record)) || (
                filter == CarRecordFilter::VisibleCareer && !IsCareerVehicleVisible(record)))
        {
            continue;
        }
        CarRecordSnapshot car;
        if (ReadCar(CarRecord(record).GetKey(), car))
        {
            cars.push_back(car);
        }
    }
    return true;
}

CareerCarCreateResult PlayerCarDatabase::TryCreateCareerCar(std::uint32_t sourceKey) const
{
    CareerCarCreateResult result;
    if (!IsValid())
    {
        return result;
    }
    if (!CanCreateCareerCar() || !CarModelAttributes::IsAvailable())
    {
        result.status = CareerCarCreateStatus::Unsupported;
        return result;
    }
    CarRecordSnapshot source;
    if (!ReadCar(sourceKey, source) || !source.frontendKey || !source.vehicleKey)
    {
        result.status = CareerCarCreateStatus::InvalidSource;
        return result;
    }
    // Validate the source's loaded model and its frontend identity before the
    // native constructor starts allocating any profile slots.
    {
        PVehicleAttributes attributes(source.vehicleKey);
        const auto* reference = attributes.GetInstance().Get(MW05::car_model_attribute::FrontendReference, 0);
        if (!GameMemory::IsReadable(reference, 12) || reference[1] != source.frontendKey || !
            AttributeCollection::Find(reference[0], reference[1]).IsValid())
        {
            result.status = CareerCarCreateStatus::InvalidSource;
            return result;
        }
    }
    if (!GetFreeCarRecordCount())
    {
        result.status = CareerCarCreateStatus::NoCarSlots;
    }
    else if (!GetFreeCustomizationRecordCount())
    {
        result.status = CareerCarCreateStatus::NoCustomizationSlots;
    }
    else if (!GetFreeCareerRecordCount())
    {
        result.status = CareerCarCreateStatus::NoCareerSlots;
    }
    else
    {
        auto* record = CreateCareerCar(sourceKey);
        // Resolve again by key; no borrowed native pointer escapes this operation.
        if (GameMemory::IsReadable(record, MW05::layout::FEPlayerCarRecordStride) && ReadCar(
                CarRecord(record).GetKey(),
                result.car
            ))
        {
            result.status = CareerCarCreateStatus::Created;
        }
        else
        {
            result.status = CareerCarCreateStatus::NativeFailure;
        }
    }
    return result;
}

bool PlayerCarDatabase::SetCareerVisibility(std::uint32_t key, bool visible) const
{
    if (!IsValid())
    {
        return false;
    }
    auto* record = FindCarRecordByKey(key);
    return record && IsCareerVehicleRecord(record) && CarRecord(record).SetCareerVisibility(visible);
}

bool PlayerCarDatabase::ReadInstalledPart(std::uint32_t key, std::size_t slot, std::int16_t& partIndex) const
{
    return FECustomizationRecord(FindCustomization(key)).ReadInstalledPart(slot, partIndex);
}

bool PlayerCarDatabase::ApplyAppearanceParts(std::uint32_t key, const CarAppearance& appearance) const
{
    auto* record = FindCustomization(key);
    CarRecordSnapshot car;
    int appearanceType = 0;
    if (!record || !CarCustomization::IsAvailable() || !ReadCar(key, car) || !appearance.ReadCarType(appearanceType))
    {
        return false;
    }
    {
        PVehicleAttributes attributes(car.vehicleKey);
        std::uint32_t modelHash = 0;
        int carType = 0;
        if (!attributes.ReadModelNameHash(modelHash) || !CarTypeDatabase::Find(modelHash, carType) || carType !=
            appearanceType)
        {
            return false;
        }
    }
    return FECustomizationRecord(record).TryWriteInstalledParts(appearance);
}

bool PlayerCarDatabase::EnsureSourceRecord(
    std::uint32_t identityA,
    std::uint32_t identityB,
    std::uint32_t sourceKey
) const
{
    if (!CarModelAttributes::IsAvailable())
    {
        return false;
    }
    if (auto* existing = FindCarRecordByKey(sourceKey))
    {
        if (CarRecord(existing).MatchesModel(identityA, identityB))
            return true;
        // Only refresh an unowned synthetic catalog source. Never rewrite an
        // owned car when an asset changes its frontend reference.
        CarRecordSnapshot source;
        if (IsCareerVehicleRecord(existing) || !ReadCar(sourceKey, source) || source.customizationHandle != 0xFF ||
            source.careerHandle != 0xFF || source.vehicleKey != identityB)
            return false;
        MW05::GetField<std::uint32_t>(existing, MW05::layout::FECarRecordIdentityA) = identityA;
        return true;
    }
    using Initialize = void(NFSMOD_THISCALL*)(void*);
    const auto initialize = reinterpret_cast<Initialize>(GameMemory::Rebase(
        MW05::address::function::InitializeFECarRecord
    ));
    if (!GameMemory::IsExecutableAddress(reinterpret_cast<void*>(initialize)))
    {
        return false;
    }
    for (std::size_t i = 0; i < MW05::layout::FEPlayerCarRecordCount; ++i)
    {
        if (IsCarRecordUsed(i))
        {
            continue;
        }
        // Native stock initialization has no customization or career ownership.
        // Publish only after initializing a complete record on the stack.
        alignas(4) std::array<std::uint8_t, 0x14> source{};
        MW05::GetField<std::uint32_t>(source.data(), MW05::layout::FECarRecordKey) = sourceKey;
        MW05::GetField<std::uint32_t>(source.data(), MW05::layout::FECarRecordIdentityA) = identityA;
        MW05::GetField<std::uint32_t>(source.data(), MW05::layout::FECarRecordIdentityB) = identityB;
        initialize(source.data());
        std::memcpy(GetCarRecord(i), source.data(), source.size());
        return true;
    }
    return false;
}

native::FECarRecord* PlayerCarDatabase::CreateCareerCar(std::uint32_t sourceKey) const
{
    const auto create = GameMemory::GetRebasedFunction<CreateCareerCarFn>(MW05::address::function::CreateNewCareerCar);
    return static_cast<native::FECarRecord*>(create(database, sourceKey));
}

native::FECarRecord* PlayerCarDatabase::GetCarRecord(std::size_t index) const
{
    if (!database || index >= GetCapacity())
    {
        return nullptr;
    }
    return reinterpret_cast<native::FECarRecord*>(
        reinterpret_cast<std::uint8_t*>(database) + MW05::layout::FEPlayerCarRecordOffset + index *
        MW05::layout::FEPlayerCarRecordStride);
}

bool PlayerCarDatabase::IsCarRecordUsed(std::size_t index) const
{
    const CarRecord record(GetCarRecord(index));
    return record.CanReadKey() && record.GetKey() != kUnusedCarRecord;
}

bool PlayerCarDatabase::IsCareerVehicleRecord(const native::FECarRecord* record) const
{
    return CarRecord(record).IsCareerVehicle();
}

bool PlayerCarDatabase::IsCareerVehicleVisible(const native::FECarRecord* record) const
{
    const auto car = CarRecord(record);
    return car.IsCareerVehicle() && car.HasCareerVisibility();
}

native::FECarRecord* PlayerCarDatabase::FindCarRecordByKey(std::uint32_t key) const
{
    if (key == kUnusedCarRecord)
    {
        return nullptr;
    }
    for (std::size_t index = 0; index < MW05::layout::FEPlayerCarRecordCount; ++index)
    {
        auto* record = GetCarRecord(index);
        if (IsCarRecordUsed(index) && CarRecord(record).GetKey() == key)
        {
            return record;
        }
    }
    return nullptr;
}

bool PlayerCarDatabase::HasSource(std::uint32_t sourceKey) const
{
    for (std::size_t index = 0; index < MW05::layout::FEPlayerCarRecordCount; ++index)
    {
        if (IsCarRecordUsed(index) && CarRecord(GetCarRecord(index)).GetKey() == sourceKey)
        {
            return true;
        }
    }
    return false;
}

native::FECarRecord* PlayerCarDatabase::FindCareerVehicle(
    std::uint32_t identityA,
    std::uint32_t identityB,
    std::uint32_t sourceKey
) const
{
    for (std::size_t index = 0; index < MW05::layout::FEPlayerCarRecordCount; ++index)
    {
        auto* record = GetCarRecord(index);
        if (!IsCarRecordUsed(index))
        {
            continue;
        }
        const auto car = CarRecord(record);
        if (!car.MatchesModel(identityA, identityB) || car.GetKey() == sourceKey)
        {
            continue;
        }
        if (IsCareerVehicleRecord(record))
        {
            return record;
        }
    }
    return nullptr;
}

void PlayerCarDatabase::SetCareerVehicleVisible(native::FECarRecord* record, bool visible) const
{
    CarRecord(record).SetCareerVisibility(visible);
}

std::uint32_t PlayerCarDatabase::GetFirstVisibleCareerVehicleKey(
    native::FECarRecord* const* excluded,
    std::size_t excludedCount
) const
{
    for (std::size_t index = 0; index < MW05::layout::FEPlayerCarRecordCount; ++index)
    {
        const auto* record = GetCarRecord(index);
        if (!IsCarRecordUsed(index))
        {
            continue;
        }
        bool isExcluded = false;
        for (std::size_t excludedIndex = 0; excludedIndex < excludedCount; ++excludedIndex)
        {
            if (record == excluded[excludedIndex])
            {
                isExcluded = true;
                break;
            }
        }
        if (!isExcluded && IsCareerVehicleVisible(record))
        {
            return CarRecord(record).GetKey();
        }
    }
    return kUnusedCarRecord;
}

std::size_t PlayerCarDatabase::GetFreeCarRecordCount() const
{
    std::size_t count = 0;
    for (std::size_t index = 0; index < MW05::layout::FEPlayerCarRecordCount; ++index)
    {
        if (!IsCarRecordUsed(index))
        {
            ++count;
        }
    }
    return count;
}

std::size_t PlayerCarDatabase::GetFreeCustomizationRecordCount() const
{
    std::size_t count = 0;
    for (std::size_t index = 0; index < MW05::layout::FECustomizationRecordCount; ++index)
    {
        const std::size_t offset = MW05::layout::FECustomizationRecordOffset + index *
                                   MW05::layout::FECustomizationRecordStride;
        if (FECustomizationRecord(
            reinterpret_cast<native::FECustomizationRecord*>(reinterpret_cast<std::uint8_t*>(database) + offset)
        ).IsFree())
        {
            ++count;
        }
    }
    return count;
}

std::size_t PlayerCarDatabase::GetFreeCareerRecordCount() const
{
    std::size_t count = 0;
    for (std::size_t index = 0; index < MW05::layout::FECareerRecordCount; ++index)
    {
        const std::size_t offset = MW05::layout::FECareerRecordOffset + index * MW05::layout::FECareerRecordStride;
        if (FECareerRecord(
            reinterpret_cast<const native::FECareerRecord*>(reinterpret_cast<const std::uint8_t*>(database) + offset)
        ).IsFree())
        {
            ++count;
        }
    }
    return count;
}

native::FECustomizationRecord* PlayerCarDatabase::FindCustomization(std::uint32_t key) const
{
    CarRecordSnapshot car;
    if (!ReadCar(key, car) || car.customizationHandle >= MW05::layout::FECustomizationRecordCount)
    {
        return nullptr;
    }
    auto* record = reinterpret_cast<native::FECustomizationRecord*>(
        reinterpret_cast<std::uint8_t*>(database) + MW05::layout::FECustomizationRecordOffset + car.customizationHandle
        * MW05::layout::FECustomizationRecordStride);
    return MW05::GetField<std::uint8_t>(record, MW05::layout::FECustomizationRecordAllocation) == car.customizationHandle
               ? record
               : nullptr;
}

CareerCarContext CareerCarContext::Resolve()
{
    auto** slot = reinterpret_cast<native::FrontendDatabase**>(GameMemory::Rebase(
        MW05::address::global::FrontendDatabase
    ));
    if (!GameMemory::IsReadable(slot) || !GameMemory::IsReadable(
            *slot,
            MW05::layout::FrontendDatabaseMinimumReadableSize
        ))
    {
        return {};
    }
    auto* profile = MW05::GetField<native::UserProfile*>(*slot, MW05::layout::FrontendDatabaseUserProfile);
    if (!GameMemory::IsReadable(
        profile,
        MW05::layout::UserProfilePlayerCarDatabase + MW05::layout::FEPlayerCarDatabaseSize
    ))
    {
        return {};
    }
    return {*slot, profile};
}

bool CareerCarContext::CanCaptureCarStable()
{
    const auto capture = GameMemory::GetRebasedFunction<CaptureCarStableFn>(MW05::address::function::CaptureCarStable);
    return GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(capture));
}

void CareerCarContext::CaptureCarStable() const
{
    const auto capture = GameMemory::GetRebasedFunction<CaptureCarStableFn>(MW05::address::function::CaptureCarStable);
    capture(frontendDatabase);
}

bool CareerCarContext::SelectCurrentCar(std::uint32_t carKey) const
{
    const auto profile = UserProfile(userProfile);
    CarRecordSnapshot car;
    if (!profile.GetCars().ReadCar(carKey, car))
    {
        return false;
    }
    return FrontendDatabase::CreateFromNative(frontendDatabase).SelectCurrentCar(profile, carKey);
}
} // namespace NFSMODSDK::MW05
