#pragma once

#include <NFSMODSDK/Game.UC08/ExecutableProfile.h>
#include <NFSMODSDK/Game.UC08/Types/NativeClasses.h>

#include <utility>

namespace NFSMODSDK::UC08
{
// Resolves a verified preferred VA. Compatibility is checked before hook installation.
template <class Signature>
class NativeFunction final
{
public:
    explicit constexpr NativeFunction(std::uintptr_t address) : m_address(address) {}

    Signature Get() const
    {
        return reinterpret_cast<Signature>(Rebase(m_address));
    }

    template <class... Args>
    decltype(auto) operator()(Args&&... args) const
    {
        return Get()(std::forward<Args>(args)...);
    }

private:
    std::uintptr_t m_address;
};

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
#endif
namespace functions
{
inline constexpr NativeFunction<void(__thiscall*)(EA::Memcard::MemcardSaveGame*)> LoadMemcard{address::MemcardLoad};
inline constexpr NativeFunction<void(__thiscall*)(EA::Memcard::MemcardSaveGame*)> ResetMemcard{address::MemcardDefaults};
inline constexpr NativeFunction<void(__thiscall*)(void*, const void*, unsigned)> ComputeMemcardDigest{
    address::ComputeMemcardDigest};
inline constexpr NativeFunction<void(__cdecl*)(FEObject*, std::uint32_t)> SetObjectColor{address::SetObjectColor};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FEUserProfileInitStage*)> InitializeUserProfileStage{
    address::InitializeUserProfileStage};
using AttribConstructor = void*(__thiscall*)(void*, unsigned, unsigned);
inline constexpr NativeFunction<const void*(__cdecl*)(unsigned, unsigned)> FindAttribCollection{
    address::FindAttribCollection};
inline constexpr NativeFunction<void*(__thiscall*)(Attrib::Instance*, const void*, unsigned)> ConstructAttribInstance{
    address::ConstructAttribInstance};
inline constexpr NativeFunction<void(__thiscall*)(void*)> DestroyAttrib{address::DestroyAttribInstance};
inline constexpr NativeFunction<CarRecord*(__thiscall*)(FEPlayerCarDB*)> AllocateRecord{address::AllocateCarRecord};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(CarRecord*)> InitializeRecord{address::InitializeCarRecord};
inline constexpr NativeFunction<CarRecord*(__thiscall*)(FEPlayerCarDB*, unsigned)> CreatePresetRecord{
    address::CreatePresetCarRecord};
inline constexpr NativeFunction<CarRecord*(__thiscall*)(FEPlayerCarDB*, unsigned)> CreateOwnedRecord{
    address::CreateOwnedCarRecord};
inline constexpr NativeFunction<void*(__thiscall*)(const CarRecord*)> GetCarCustomization{
    address::GetCarCustomization};
inline constexpr NativeFunction<void(__thiscall*)(void*)> ConstructCarRide{address::ConstructCarRide};
inline constexpr NativeFunction<void(__thiscall*)(void*)> DestroyCarRide{address::DestroyCarRide};
inline constexpr NativeFunction<void(__thiscall*)(void*, unsigned)> LoadCarRidePreset{address::LoadCarRidePreset};
inline constexpr NativeFunction<void(__thiscall*)(void*, const void*)> ApplyCarRide{address::ApplyCarRide};
inline constexpr NativeFunction<void(__thiscall*)(void*, unsigned)> SetCustomizationVehicle{
    address::SetCustomizationVehicle};
// The entry at CarIsUnlocked is a bare indirect jump, with no saved registers.
inline constexpr NativeFunction<bool(__thiscall*)(const CarRecord*)> CarIsUnlocked{address::CarIsUnlockedTarget};
inline constexpr NativeFunction<const void*(__thiscall*)(const Attrib::Instance*, unsigned, unsigned)> GetAttribData{
    address::GetAttribData};
inline constexpr NativeFunction<const char*(__cdecl*)(unsigned, const void*)> FindLanguageString{
    address::FindLanguageString};
inline constexpr NativeFunction<const char*(__cdecl*)(unsigned)> GetLanguageString{address::GetLanguageString};
inline constexpr NativeFunction<const char*(__cdecl*)(unsigned)> FindRawLanguageString{address::RawLanguageLookup};
inline constexpr NativeFunction<unsigned(__thiscall*)(const CarRecord*)> CarLabel{address::CarLabel};
inline constexpr NativeFunction<void*(__thiscall*)(void*, unsigned)> FindScreen{address::FindScreen};
inline constexpr NativeFunction<std::uintptr_t(__cdecl*)(void*, const char*, void*, unsigned)> InvokeScreenMethod{
    address::InvokeScreenMethod};
inline constexpr NativeFunction<void(__thiscall*)(FE::FECars*, float)> SetCarHeat{address::SetCarHeat};
inline constexpr NativeFunction<unsigned(__thiscall*)(const CarRecord*)> CarFrontend{address::CarFrontend};
inline constexpr NativeFunction<unsigned(__thiscall*)(const CarRecord*, unsigned)> CarUnlock{address::CarUnlock};
inline constexpr NativeFunction<unsigned(__cdecl*)(unsigned)> FrontendManufacturer{address::FrontendManufacturer};
inline constexpr NativeFunction<unsigned(__cdecl*)(unsigned, unsigned)> ManufacturerLabel{address::ManufacturerLabel};
inline constexpr NativeFunction<void(__thiscall*)(CarVector*, const CarRow*)> AppendRow{address::AppendCarRow};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(DALManager*, void*, unsigned)> ExecuteQuery{
    address::ExecuteDALQuery};
inline constexpr NativeFunction<void(__thiscall*)(DALManager*, unsigned, unsigned*, int, int, int)> GetInt{
    address::GetDALInt};
inline constexpr NativeFunction<bool(__thiscall*)(DALManager*, unsigned, unsigned, int, int, int)> SetInt{
    address::SetDALInt};
inline constexpr NativeFunction<unsigned(__cdecl*)(const char*, const char*, const char*, unsigned)> ReadDatabaseInt{
    address::ReadDatabaseInt};
inline constexpr NativeFunction<void(__cdecl*)(const char*, const char*, const char*, unsigned, unsigned)>
    WriteDatabaseInt{address::WriteDatabaseInt};
inline constexpr NativeFunction<void*(__cdecl*)()> GetCarSelection{address::GetCarSelection};
inline constexpr NativeFunction<void(__thiscall*)(void*, unsigned)> SetSelectedCar{address::SetSelectedCar};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FECarsStateManager*)> InitializeCars{
    address::InitializeCars};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FECarsStateManager*, unsigned)> DestroyCars{
    address::DestroyCars};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FECarsStateManager*, unsigned, unsigned, unsigned)>
    SelectCars{address::SelectCars};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FECarLotStateManager*)> InitializeCarLot{
    address::InitializeCarLot};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FECarLotStateManager*, unsigned, unsigned, unsigned)>
    SelectCarLot{address::SelectCarLot};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FEMyCarsStateManager*)> InitializeMyCars{
    address::InitializeMyCars};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FEMyCarsStateManager*, unsigned, unsigned, unsigned)>
    SelectMyCars{address::SelectMyCars};
inline constexpr NativeFunction<void(__thiscall*)(FEMyCarsStateManager*)> SellGarage{address::SellGarage};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FEMyCarsStateManager*, unsigned)> GarageDialogResult{
    address::GarageDialogResult};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(void*)> ExecuteRemoveCustomizableCar{
    address::ExecuteRemoveCustomizableCar};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FEMyCarsStateManager*, unsigned)> SelectGarageRow{
    address::SelectGarageRow};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FEMyCarsStateManager*, unsigned)> ActivateGarageRow{
    address::ActivateGarageRow};
inline constexpr NativeFunction<std::uintptr_t(__thiscall*)(FEMyCarsStateManager*, unsigned, unsigned)> RefreshGarage{
    address::RefreshGarage};
inline constexpr NativeFunction<void(__thiscall*)(FEMyCarsStateManager*)> ProcessFrontendTransitions{
    address::ProcessFrontendTransitions};
inline constexpr NativeFunction<void(__thiscall*)(FEMyCarsStateManager*, unsigned)> SetGarageControls{
    address::SetGarageControls};
inline constexpr NativeFunction<void(__cdecl*)(unsigned, TreeLink*)> BuildMenuTree{address::BuildMenuTree};
inline constexpr NativeFunction<void(__thiscall*)(TreeLink*)> DestroyMenuTree{address::DestroyMenuTree};
inline constexpr NativeFunction<void(__cdecl*)(void*, const char*, void*, unsigned, const char*)>
    InvokeScreenStringMethod{address::InvokeScreenStringMethod};
inline constexpr NativeFunction<void(__thiscall*)(FE::FEMainMenu*)> RefreshMenuScreen{address::RefreshMenuScreen};
inline constexpr NativeFunction<FE::FEMainMenu::PublishMethod> SetTree{address::SetMenuTree};
inline constexpr NativeFunction<FE::FEMainMenu::PublishMethod> ReplaceTree{address::ReplaceMenuTree};
} // namespace functions
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
} // namespace NFSMODSDK::UC08
