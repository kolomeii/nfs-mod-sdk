#pragma once

#include <NFSMODSDK/Game.UC08/ExecutableProfile.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace NFSMODSDK::UC08::player_performance
{
namespace address
{
inline constexpr std::uintptr_t InstanceGetData = 0x00464980;
inline constexpr std::uintptr_t CollectionDataJump = 0x00464986;
inline constexpr std::uintptr_t CollectionGetData = 0x00464650;
inline constexpr std::uintptr_t BuildTuning = 0x006DCFB0;
inline constexpr std::uintptr_t BlendTuning = 0x006DD3B0;
inline constexpr std::uintptr_t BuildTuningCall = 0x006E1FF4;
inline constexpr std::uintptr_t RideTuningCall = 0x008815F0;
inline constexpr std::uintptr_t CustomizationTuningCall = 0x00884487;
} // namespace address

inline constexpr unsigned CarTuningAttribute = 0xF1E1032A;
inline constexpr std::size_t CollectionKey = 0x10;
inline constexpr std::size_t CollectionLayout = 0x18;
inline constexpr std::size_t VehicleName = 0x18;
inline constexpr unsigned NitrousCapacityAttribute = 0xAA032196;
inline constexpr std::size_t NitrousCapacity = 0xAF0;
inline constexpr std::size_t InstanceData = 0x04;
inline constexpr std::size_t InstanceFlags = 0x0C;
inline constexpr unsigned MutableInstance = 1;

struct RefSpec
{
    unsigned classKey;
    unsigned collectionKey;
    unsigned reference;
};
static_assert(sizeof(RefSpec) == 0x0C);

struct Baseline
{
    unsigned vehicle;
    unsigned original;
    RefSpec replacement;
    std::string_view name;
    unsigned upper;
};

// Replace the original base with stock physics and use the matching road car's
// highend upper endpoint. The lower endpoint stays stock, including zero-grade
// ride reconstruction. Preserve generated, individually tuned cars. Stock
// endpoints carry NOS_CAPACITY 0 and highend 5: nitrous comes only from upgrades.
inline constexpr std::array<Baseline, 4> Baselines = {{
    // nis_sky_r34_99_highend -> for_mus_gt_06
    {police_vehicle::Cruiser, 0x8ABC9BE6, {CarTuningAttribute, 0xB65A1807, 0}, "player_cop_car_mid_05", 0xB8A0F6D5},
    // lam_gal_560_09_highend -> nis_sky_r34_99
    {police_vehicle::Interceptor, 0x112F1193, {CarTuningAttribute, 0xB5F4074A, 0}, "player_cop_car_mus_08", 0x8ABC9BE6},
    // for_foc_st_07_highend -> for_foc_st_07
    {police_vehicle::Suv, 0x34332C2A, {CarTuningAttribute, 0x85989813, 0}, "player_cop_car_suv_04", 0x34332C2A},
    // bug_vey_164_08_highend -> nis_gtr_r35_08
    {police_vehicle::Gtr, 0xC398B5B4, {CarTuningAttribute, 0x5AF415AD, 0}, "player_cop_car_911_tur_06", 0xC7C707C5},
}};

inline constexpr std::array<unsigned char, 17> BuildTuningPrefix = {
    0x6A, 0xFF, 0x68, 0x29, 0xB8, 0xBA, 0x00, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x50, 0x83, 0xEC, 0x7C};
inline constexpr std::array<unsigned char, 17> BlendTuningPrefix = {
    0x6A, 0xFF, 0x68, 0x71, 0xB8, 0xBA, 0x00, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x50, 0x83, 0xEC, 0x14};

inline constexpr std::array<unsigned char, 16> InstanceGetDataPrefix = {0x8B, 0x09, 0x85, 0xC9, 0x74, 0x05, 0xE9, 0xC5,
                                                                        0xFC, 0xFF, 0xFF, 0x33, 0xC0, 0xC2, 0x08, 0x00};
inline constexpr std::array<unsigned char, 15> CollectionGetDataPrefix = {
    0x8B, 0x54, 0x24, 0x04, 0x8D, 0x44, 0x24, 0x04, 0x50, 0x52, 0xE8, 0x31, 0xF0, 0xFF, 0xFF};
} // namespace NFSMODSDK::UC08::player_performance
