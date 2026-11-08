#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Resource/Attributes.h>
#include <array>

namespace NFSMODSDK::MW05
{
// Owns a constructed Attrib::Gen::pvehicle instance. Native references must
// be released exactly once; borrowed attribute instances are never destroyed.
class PVehicleAttributes final
{
public:
    explicit PVehicleAttributes(std::uint32_t key);
    ~PVehicleAttributes();
    bool ReadModelNameHash(std::uint32_t& hash) const;
    PVehicleAttributes(const PVehicleAttributes&) = delete;
    PVehicleAttributes& operator=(const PVehicleAttributes&) = delete;

    AttributeInstance GetInstance()
    {
        return AttributeInstance(
            reinterpret_cast<native::AttributeInstance*>(m_constructed ? m_storage.data() : nullptr)
        );
    }

private:
    alignas(4) std::array<std::uint8_t, 0x14> m_storage{};
    bool m_constructed = false;
};
} // namespace NFSMODSDK::MW05
