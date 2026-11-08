#pragma once

#include <NFSMODSDK/Core/NativeFunction.h>
#include <NFSMODSDK/Core/CallingConventions.h>
#include <NFSMODSDK/Game.MW05/Forward.h>
#include <NFSMODSDK/Game.MW05/Vehicle/VehicleCustomizationAbi.h>

namespace NFSMODSDK::MW05::abi::vehicle_customization::functions
{
inline constexpr NativeFunction<void(NFSMOD_THISCALL*)(native::Ride*, int, int, int, int)>
    InitializeRide{MW05::abi::VehicleCustomization::InitRide};
inline constexpr NativeFunction<void(NFSMOD_THISCALL*)(native::Ride*)>
    RandomizeParts{MW05::abi::VehicleCustomization::RandomParts};
inline constexpr NativeFunction<void(NFSMOD_THISCALL*)(native::Ride*)>
    RandomizePaint{MW05::abi::VehicleCustomization::RandomPaint};
inline constexpr NativeFunction<const native::CarPart*(NFSMOD_THISCALL*)(const native::Ride*, unsigned)>
    GetRidePart{MW05::abi::VehicleCustomization::GetRidePart};
inline constexpr NativeFunction<void(NFSMOD_THISCALL*)(native::FECustomizationRecord*)>
    ConstructCustomization{MW05::abi::VehicleCustomization::ConstructCustomization};
inline constexpr NativeFunction<void(NFSMOD_THISCALL*)(native::FECustomizationRecord*, const native::Ride*)>
    WriteRide{MW05::abi::VehicleCustomization::WriteRide};
inline constexpr NativeFunction<int(NFSMOD_THISCALL*)(void*, std::uint32_t)>
    FindCarType{MW05::abi::VehicleCustomization::FindCarType};
} // namespace NFSMODSDK::MW05::abi::vehicle_customization::functions
