#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

#include <NFSMODSDK/Game.MW05/Vehicle/CarAppearance.h>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed native customization record; does not own its storage.
// Native calls require CarCustomization::IsAvailable().
class FECustomizationRecord final
{
public:
    explicit FECustomizationRecord(native::FECustomizationRecord* object) :
        m_object(object)
    {
    }

    void Initialize() const;
    bool IsFree() const;
    void WriteAppearanceParts(CarAppearance appearance) const;
    bool ReadInstalledPart(std::size_t slot, std::int16_t& partIndex) const;
    // Occupied record only. Copies visual part indices, preserving handle,
    // physics and tuning. The caller must verify the appearance's model first.
    bool TryWriteInstalledParts(CarAppearance appearance) const;

private:
    native::FECustomizationRecord* m_object;
};
} // namespace NFSMODSDK::MW05
