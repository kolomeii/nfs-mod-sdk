#include <NFSMODSDK/Game.MW05/Vehicle/CarModelAttributesAbi.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CarModelAttributes.h>
#include <NFSMODSDK/Game.MW05/Vehicle/PvehicleAttributes.h>

#include <array>
#include <NFSMODSDK/Game.MW05/Vehicle/CarTypeDatabase.h>
#include <cstring>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
namespace
{
template <std::size_t N>
bool MatchesModelSignature(std::uintptr_t address, const std::uint8_t (&expected)[N])
{
    const auto* code = reinterpret_cast<const void*>(GameMemory::Rebase(address));
    return GameMemory::IsExecutableAddress(code) && GameMemory::IsReadable(code, N) && !std::memcmp(code, expected, N);
}
} // namespace

bool CarModelAttributes::IsAvailable()
{
    // Verify once for this loaded executable; none of these entrypoints is patched by this mod.
    static const bool available =
    MatchesModelSignature(MW05::address::function::BuildStringHash, MW05::abi::CarModelAttributes::ModelNameHashSignature) &&
    MatchesModelSignature(
        MW05::address::function::AttribFindCollection,
        MW05::abi::CarModelAttributes::FindCollectionSignature
    ) && MatchesModelSignature(
        MW05::address::function::ConstructPVehicleAttributes,
        MW05::abi::CarModelAttributes::ConstructPvehicleSignature
    ) && MatchesModelSignature(MW05::address::function::AttributeGet, MW05::abi::CarModelAttributes::GetAttributeSignature) &&
    MatchesModelSignature(
        MW05::address::function::DestroyAttributeInstance,
        MW05::abi::CarModelAttributes::DestroyAttributeSignature
    ) && MatchesModelSignature(
        MW05::address::function::InitializeFECarRecord,
        MW05::abi::CarModelAttributes::InitializeCarTypeSignature
    );
    return available;
}

bool CarModelAttributes::Resolve(const char* lower, std::uint32_t& frontendKey, std::uint32_t& pvehicleKey)
{
    if (!lower || !IsAvailable())
    {
        return false;
    }
    pvehicleKey = HashName(lower);
    if (!AttributeCollection::Find(MW05::car_model_attribute::PvehicleClass, pvehicleKey).IsValid())
    {
        return false;
    }
    PVehicleAttributes attributes(pvehicleKey);
    const auto* reference = attributes.GetInstance().Get(MW05::car_model_attribute::FrontendReference, 0);
    if (!GameMemory::IsReadable(reference, 12) || !reference[0] || !reference[1] || !AttributeCollection::Find(
            reference[0],
            reference[1]
        ).IsValid())
    {
        return false;
    }
    frontendKey = reference[1];
    return true;
}

bool CarModelAttributes::CanLoad(std::uint32_t frontendKey, std::uint32_t pvehicleKey)
{
    if (!IsAvailable() || !AttributeCollection::Find(MW05::car_model_attribute::PvehicleClass, pvehicleKey).
        IsValid())
        return false;
    PVehicleAttributes attributes(pvehicleKey);
    const auto* reference = attributes.GetInstance().Get(MW05::car_model_attribute::FrontendReference, 0);
    std::uint32_t model = 0;
    int carType = 0;
    return GameMemory::IsReadable(reference, 12) && reference[0] && frontendKey &&
           AttributeCollection::Find(reference[0], frontendKey).IsValid() && attributes.ReadModelNameHash(model) &&
           CarTypeDatabase::Find(model, carType);
}

std::uint32_t CarModelAttributes::HashName(const char* name)
{
    using Hash = std::uint32_t(NFSMOD_CDECL*)(const char*);
    return GameMemory::GetRebasedFunction<Hash>(MW05::address::function::BuildStringHash)(name);
}
} // namespace NFSMODSDK::MW05
