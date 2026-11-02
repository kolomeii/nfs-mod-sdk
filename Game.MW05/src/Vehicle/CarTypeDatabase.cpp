#include <NFSMODSDK/Game.MW05/Vehicle/CarTypeDatabase.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleCustomizationFunctionsAbi.h>

namespace NFSMODSDK::MW05
{
bool CarTypeDatabase::Find(std::uint32_t modelHash, int& carType)
{
    using Profile = MW05::abi::VehicleCustomization;
    if (!GameMemory::MatchesCode(Profile::FindCarType, Profile::FindCarTypeSignature))
    {
        return false;
    }
    const auto type = MW05::abi::vehicle_customization::functions::FindCarType(
        reinterpret_cast<void*>(GameMemory::Rebase(MW05::address::global::CarTypeDatabase)),
        modelHash
    );
    if (type < 0 || type >= Profile::InvalidCarType)
    {
        return false;
    }
    carType = type;
    return true;
}
} // namespace NFSMODSDK::MW05
