#include <NFSMODSDK/Game.MW05/Vehicle/CarCustomization.h>
#include <NFSMODSDK/Game.MW05/Vehicle/PvehicleAttributes.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CarAppearance.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CustomizationRecord.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CarTypeDatabase.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleCustomizationAbi.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
namespace
{
using Profile = MW05::abi::VehicleCustomization;
// Installed PE32 SHA256 325304a2cdd5d1d5789c09c90d249774743d1b273889b1093339ac922d56a968.

bool IsSupported()
{
    struct Signature
    {
        std::uintptr_t address;
        const std::uint8_t (&bytes)[16];
    };
    static constexpr Signature signatures[] = {
        {Profile::ConstructPvehicle, Profile::ConstructPvehicleSignature},
        {Profile::DestroyAttribute, Profile::DestroyAttributeSignature},
        {Profile::ModelNameHash, Profile::ModelNameHashSignature},
        {Profile::FindCarType, Profile::FindCarTypeSignature},
        {Profile::InitRide, Profile::InitRideSignature},
        {Profile::RandomParts, Profile::RandomPartsSignature},
        {Profile::RandomPaint, Profile::RandomPaintSignature},
        {Profile::ConstructCustomization, Profile::ConstructCustomizationSignature},
        {Profile::WriteRide, Profile::WriteRideSignature},
    };
    for (const auto& signature : signatures)
    {
        if (!GameMemory::MatchesCode(signature.address, signature.bytes))
        {
            return false;
        }
    }
    return true;
}
} // namespace

bool CarCustomization::IsAvailable()
{
    static const bool available = IsSupported();
    return available;
}

// Same customization pipeline as the race participant factory at 5E8F5E.
CarCustomizationStatus CarCustomization::GenerateRandomAppearance(std::uint32_t key)
{
    Reset();
    if (!IsAvailable())
    {
        return CarCustomizationStatus::Unsupported;
    }
    if (!key)
    {
        return CarCustomizationStatus::InvalidModel;
    }
    int type = Profile::InvalidCarType;
    {
        PVehicleAttributes attributes(key);
        std::uint32_t modelHash = 0;
        if (!attributes.ReadModelNameHash(modelHash) || !CarTypeDatabase::Find(modelHash, type))
        {
            return CarCustomizationStatus::InvalidModel;
        }
    } // Release native attribute references before constructing the appearance.
    alignas(4) std::uint8_t storage[Profile::RideSize]{};
    const CarAppearance appearance(reinterpret_cast<native::Ride*>(storage));
    appearance.Initialize(type);
    appearance.RandomizeParts();
    appearance.RandomizePaint();
    const FECustomizationRecord customization(reinterpret_cast<native::FECustomizationRecord*>(m_record.data()));
    customization.Initialize();
    customization.WriteAppearanceParts(appearance);
    m_modelKey = key;
    return CarCustomizationStatus::Ready;
}

void CarCustomization::Reset()
{
    // FE record stores part indices and values; it owns no native allocations.
    m_modelKey = 0;
    m_record.fill(0);
}

native::FECustomizationRecord* CarCustomization::GetNativeObject()
{
    return m_modelKey ? reinterpret_cast<native::FECustomizationRecord*>(m_record.data()) : nullptr;
}
} // namespace NFSMODSDK::MW05
