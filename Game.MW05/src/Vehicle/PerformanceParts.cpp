#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Vehicle/PerformanceParts.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleCustomizationAbi.h>

namespace NFSMODSDK::MW05
{
bool SelectablePart::ReadPrice(int& price) const
{
    constexpr auto offset = MW05::abi::VehicleCustomization::SelectablePartPrice;
    if (!GameMemory::IsReadable(m_part, offset + sizeof(int)))
    {
        return false;
    }
    price = MW05::GetField<int>(m_part, offset);
    return true;
}

bool SelectablePart::SetPrice(int price) const
{
    constexpr auto offset = MW05::abi::VehicleCustomization::SelectablePartPrice;
    if (price < 0 || !GameMemory::IsReadable(m_writable, offset + sizeof(int)))
    {
        return false;
    }
    MW05::GetField<int>(m_writable, offset) = price;
    return true;
}

bool SelectablePart::ReadPerformanceUpgrade(PerformancePartType& type, int& upgradeLevel) const
{
    if (!GameMemory::IsReadable(m_part, 0x2C))
    {
        return false;
    }
    const int nativeType = MW05::GetField<int>(m_part, 0x18);
    if (!MW05::GetField<std::uint8_t>(m_part, 0x1C) || MW05::GetField<std::uint8_t>(m_part, 0x28) || nativeType < 0 ||
        nativeType > 6)
    {
        return false;
    }
    const int value = MW05::GetField<int>(m_part, 0x14);
    if (value < 0 || value >= 7)
    {
        return false;
    }
    type = static_cast<PerformancePartType>(nativeType);
    upgradeLevel = value;
    return true;
}

bool CarCustomizeManager::ReadPerformancePackage(
    SelectablePart part,
    PerformancePartType& type,
    int& level
) const
{
    if (!GameMemory::IsReadable(m_manager, 0x18))
    {
        return false;
    }
    int upgradeLevel = 0;
    if (!part.ReadPerformanceUpgrade(type, upgradeLevel))
    {
        return false;
    }
    if (!upgradeLevel)
    {
        level = 0;
        return true;
    }
    using GetMaxLevel = int(NFSMOD_CDECL*)(void*, PerformancePartType);
    const auto get = GameMemory::GetRebasedFunction<GetMaxLevel>(MW05::address::function::GetPhysicsUpgradeMaxLevel);
    const int maximum = get(reinterpret_cast<std::uint8_t*>(m_manager) + 8, type);
    if (maximum <= 0 || maximum > GetPerformancePackageCount(type) || upgradeLevel > maximum)
    {
        return false;
    }
    // Native GetPerformancePartsList/Setup normalize against the vehicle's maximum.
    level = upgradeLevel + GetPerformancePackageCount(type) - maximum;
    return true;
}
} // namespace NFSMODSDK::MW05
