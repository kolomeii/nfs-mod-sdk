#pragma once

#include <cstdint>

namespace NFSMODSDK::UC08
{
inline constexpr std::uint32_t FreeroamTreeId = 0x11;
inline constexpr std::uint32_t PursuitTreeId = 0x17;
// Reserved extension ID, distinct from the native Cars action.
inline constexpr std::uint32_t PoliceModeItemId = 0x5043;
inline constexpr std::uint32_t InterceptorItemId = 0x5044;

namespace menu
{
inline constexpr unsigned Resume = 0x31;
inline constexpr unsigned QuickRace = 0x22;
inline constexpr unsigned QuickRaceAlternate = 0x23;
inline constexpr unsigned Online = 0x32;
inline constexpr unsigned RestartEvent = 0x2F;
inline constexpr unsigned QuitEvent = 0x30;
inline constexpr unsigned Cars = 0x21;
inline constexpr unsigned DriverSkills = 0x25;
inline constexpr unsigned CarsRoot = 0x8A;
inline constexpr unsigned Garage = 0x8B;
inline constexpr unsigned Shop = 0x8C;
inline constexpr unsigned Styling = 0x8D;
inline constexpr unsigned Performance = 0x8E;
inline constexpr unsigned America = 0xCD;
inline constexpr unsigned Europe = 0xCE;
inline constexpr unsigned Japan = 0xCF;
inline constexpr unsigned CarsLabel = 0x60579FA5;
inline constexpr unsigned AmericanRegion = 0x10000;
inline constexpr unsigned StockRowType = 4;
inline constexpr unsigned PoliceCruiserLabel = 0xDE8DA66D; // PC_VEHICLE_CRUISER
inline constexpr unsigned PoliceInterceptorLabel = 0xB8C0CCFF; // PC_VEHICLE_INTERCEPTOR
inline constexpr unsigned PoliceSuvLabel = 0xB2994BEE; // PC_VEHICLE_SUV
inline constexpr unsigned PoliceGtrLabel = 0xB29918BD; // PC_VEHICLE_GTR
inline constexpr unsigned Police911Label = 0xB298D88B; // PC_VEHICLE_911
} // namespace menu
namespace dal
{
inline constexpr unsigned ActiveCar = 0x1773;
}
} // namespace NFSMODSDK::UC08
