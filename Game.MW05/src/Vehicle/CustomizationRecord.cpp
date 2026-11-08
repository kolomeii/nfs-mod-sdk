#include <NFSMODSDK/Game.MW05/Vehicle/CustomizationRecord.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleCustomizationFunctionsAbi.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::VehicleCustomization;

void FECustomizationRecord::Initialize() const
{
    MW05::abi::vehicle_customization::functions::ConstructCustomization(m_object);
}

bool FECustomizationRecord::IsFree() const
{
    return GameMemory::IsReadable(m_object, MW05::layout::FECustomizationRecordAllocation + 1) && MW05::GetField<
               std::uint8_t>(m_object, MW05::layout::FECustomizationRecordAllocation) == MW05::car_record::InvalidIndex;
}

void FECustomizationRecord::WriteAppearanceParts(CarAppearance appearance) const
{
    MW05::abi::vehicle_customization::functions::WriteRide(m_object, appearance.GetNativeObject());
}

bool FECustomizationRecord::ReadInstalledPart(std::size_t slot, std::int16_t& partIndex) const
{
    partIndex = -1;
    if (slot >= Profile::PartSlotCount || !GameMemory::IsReadable(m_object, MW05::layout::FECustomizationRecordStride))
    {
        return false;
    }
    partIndex = MW05::GetField<std::int16_t>(m_object, Profile::InstalledParts + slot * sizeof(std::int16_t));
    return true;
}

bool FECustomizationRecord::TryWriteInstalledParts(CarAppearance appearance) const
{
    if (!GameMemory::IsReadable(m_object, MW05::layout::FECustomizationRecordStride) || IsFree() || !
        GameMemory::IsReadable(appearance.GetNativeObject(), Profile::RideSize) || !GameMemory::MatchesCode(
            Profile::WriteRide,
            Profile::WriteRideSignature
        ))
    {
        return false;
    }
    // Native 56F2F0 writes exactly the 139 int16 part slots; do not reinitialize
    // the record here, as that would release its allocation handle.
    WriteAppearanceParts(appearance);
    return true;
}
} // namespace NFSMODSDK::MW05
