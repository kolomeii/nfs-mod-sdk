#pragma once

#include <NFSMODSDK/Game.UC08/Layouts.h>

#include <cstdint>

namespace NFSMODSDK::UC08
{
struct CarRow;

// Recovered layouts; original record/container type names are not established.
struct CarRecord
{
    static constexpr unsigned InvalidHandle = 0xFFFFFFFF;
    static constexpr unsigned StockFlag = 1;
    static constexpr unsigned OwnedFlag = 2;
    static constexpr unsigned UnavailableFlag = 0x100; // Excluded by the native career-car count.
    static constexpr unsigned NonStockFlags = 0x1A;
    static constexpr unsigned PresetTemplateFlags = 0x18;
    static constexpr unsigned CareerPresetFlag = 0x08;
    static constexpr unsigned AllRegions = 0xF0000;

    bool IsValid() const;
    bool IsOwned() const;
    // Complete owned record. Owned service cars carry UnavailableFlag (F0102),
    // which keeps them out of the career count but not out of the native garage.
    bool IsUsable() const;
    bool IsDriveable() const;
    bool IsStock() const;
    bool IsPresetTemplate() const;
    void InitializeCareerPresetTemplate();
    bool ReplaceOwnedPreset(unsigned vehicleKey, unsigned presetKey);
    void SetStockVisible(bool visible);
    CarRow GetStockRow() const;

    std::uint32_t handle, frontendKey, vehicleKey, presetKey, flags;
    unsigned char customization, career, field16, field17;
    std::uint32_t field18;
};

struct CarRow
{
    std::uint32_t label, manufacturer, unlock, price, region, field14, handle, field1c;
    float field20;
};

struct CarVector
{
    bool IsValid() const;
    bool ContainsHandle(unsigned handle) const;
    unsigned GetCount() const;
    void Append(const CarRow& row);

    CarRow* begin;
    CarRow* end;
    CarRow* capacity;
    std::uint32_t field0c;
};

static_assert(sizeof(CarRecord) == layout::CarRecordSize);
static_assert(sizeof(CarRow) == layout::CarRowSize);
} // namespace NFSMODSDK::UC08
