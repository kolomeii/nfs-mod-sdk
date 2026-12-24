#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>
#include <NFSMODSDK/Game.UC08/NativeClasses.h>

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>

namespace NFSMODSDK::UC08
{

void FEObject::SetColor(std::uint32_t color)
{
    functions::SetObjectColor(this, color);
}

std::uintptr_t FEUserProfileInitStage::Initialize()
{
    return BoundFunction(functions::InitializeUserProfileStage, GetExecutableBindings().initProfile)(this);
}

Database::UserProfile* Database::UserProfile::GetInstance()
{
    return ReadPreferred<UserProfile*>(GetExecutableBindings().profileSingleton);
}

FEPlayerCarDB* Database::UserProfile::GetCarDB()
{
    return Field<FEPlayerCarDB>(this, GetExecutableBindings().carDatabaseOffset);
}

DALManager* DALManager::GetInstance()
{
    return reinterpret_cast<DALManager*>(Rebase(GetExecutableBindings().dalManager));
}

std::uintptr_t DALManager::Execute(void* query, unsigned index)
{
    return BoundFunction(functions::ExecuteQuery, GetExecutableBindings().executeQuery)(this, query, index);
}

unsigned DALManager::GetInt(unsigned command, int a, int b, int c)
{
    unsigned value = CarRecord::InvalidHandle;
    BoundFunction(functions::GetInt, GetExecutableBindings().getDalInt)(this, command, &value, a, b, c);
    return value;
}

unsigned DALManager::GetActiveCarHandle()
{
    return GetInt(dal::ActiveCar);
}

void DALManager::RestoreActiveCar(unsigned preferredHandle)
{
    auto* profile = Database::UserProfile::GetInstance();
    if (!profile)
    {
        return;
    }
    const auto active = profile->RepairActiveCar(preferredHandle);
    if (!GetExecutableBindings().hasShowroomRestore || active == CarRecord::InvalidHandle ||
        !MatchesBytes(address::GetCarSelection, address::GetCarSelectionPrefix) ||
        !MatchesBytes(address::SetSelectedCar, address::SetSelectedCarPrefix) ||
        !MatchesBytes(address::SetDALInt, address::SetDALIntPrefix))
    {
        return;
    }
    auto* database = profile->GetCarDB();
    // Without an accepted preference, a driveable showroom override or selection is left as it is.
    const auto replaces = [&](unsigned handle)
    {
        const auto* record = database->FindRecord(handle);
        return !record || (handle != active && (preferredHandle == active || !record->IsDriveable()));
    };
    const bool restoreOverride = replaces(GetActiveCarHandle());
    if (auto* selection = functions::GetCarSelection())
    {
        if (replaces(ReadMemory<unsigned>(Field<unsigned>(selection, layout::SelectedCarHandle),
                                          CarRecord::InvalidHandle)))
        {
            functions::SetSelectedCar(selection, active);
        }
    }
    if (restoreOverride)
    {
        // SetInt may address only the frontend override. RepairActiveCar has
        // already repaired the persistent UserData value independently.
        functions::SetInt(this, dal::ActiveCar, active, -1, -1, -1);
    }
}

FECarsStateManager* FECarsStateManager::GetInstance()
{
    return ReadPreferred<FECarsStateManager*>(GetExecutableBindings().carsSingleton);
}

std::uintptr_t FECarsStateManager::Initialize()
{
    return BoundFunction(functions::InitializeCars, GetExecutableBindings().carsInitialize)(this);
}

std::uintptr_t FECarsStateManager::Destroy(unsigned flags)
{
    return BoundFunction(functions::DestroyCars, GetExecutableBindings().carsDestroy)(this, flags);
}

std::uintptr_t FECarsStateManager::Select(unsigned id, unsigned a, unsigned b)
{
    return BoundFunction(functions::SelectCars, GetExecutableBindings().carsSelect)(this, id, a, b);
}

std::uintptr_t FECarLotStateManager::Initialize()
{
    return functions::InitializeCarLot(this);
}

std::uintptr_t FECarLotStateManager::Select(unsigned id, unsigned a, unsigned b)
{
    return functions::SelectCarLot(this, id, a, b);
}

std::uintptr_t FEMyCarsStateManager::Initialize()
{
    return functions::InitializeMyCars(this);
}

bool FEMyCarsStateManager::IsOwnedGarage() const
{
    return ReadMemory<unsigned>(Field<unsigned>(this, layout::MyCarsMode), CarRecord::InvalidHandle) ==
           layout::OwnedGarageMode;
}

unsigned FEMyCarsStateManager::GetSelectedCarHandle() const
{
    if (!IsOwnedGarage())
    {
        return CarRecord::InvalidHandle;
    }
    const auto rows = ReadMemory<CarVector>(Field<CarVector>(this, layout::GarageRows));
    const auto index = ReadMemory<unsigned>(Field<unsigned>(this, layout::GarageSelectedIndex), CarRecord::InvalidHandle);
    return rows.IsValid() && index < rows.GetCount() ? rows.begin[index].handle : CarRecord::InvalidHandle;
}

void FEMyCarsStateManager::Sell()
{
    BoundFunction(functions::SellGarage, GetExecutableBindings().sellGarage)(this);
}

bool FEMyCarsStateManager::IsRemovalConfirmation() const
{
    const auto state = ReadMemory<unsigned>(Field<unsigned>(this, layout::GarageDialogState));
    return state >= layout::FirstGarageRemovalState && state <= layout::LastGarageRemovalState;
}

std::uintptr_t FEMyCarsStateManager::OnDialogResult(unsigned result)
{
    return BoundFunction(functions::GarageDialogResult, GetExecutableBindings().garageDialogResult)(this, result);
}

std::uintptr_t FEMyCarsStateManager::SelectRow(unsigned index)
{
    return BoundFunction(functions::SelectGarageRow, GetExecutableBindings().garage.selectRow)(this, index);
}

std::uintptr_t FEMyCarsStateManager::ActivateRow(unsigned index)
{
    return BoundFunction(functions::ActivateGarageRow, GetExecutableBindings().garage.activateRow)(this, index);
}

std::uintptr_t FEMyCarsStateManager::Refresh(unsigned result, unsigned visible)
{
    return BoundFunction(functions::RefreshGarage, GetExecutableBindings().garage.refresh)(this, result, visible);
}

void FEMyCarsStateManager::ReturnToCarsMenu(void (*publish)(FE::FEMainMenu&, TreeLink&))
{
    auto* parent = ReadMemory<FECarsStateManager*>(Field<FECarsStateManager*>(this, layout::FrontendParent));
    if (!parent || parent != FECarsStateManager::GetInstance())
    {
        return;
    }
    const auto& bindings = GetExecutableBindings();
    const auto& garage = bindings.garage;
    auto* manager = ReadPreferred<void*>(bindings.feManagerSingleton);
    const auto find = BoundFunction(functions::FindScreen, bindings.findScreen);
    auto* screen = manager ? static_cast<FE::FEMainMenu*>(find(manager, car_ui::CarsScreen)) : nullptr;
    if (!screen)
    {
        return;
    }
    TreeLink tree{&tree, &tree};
    BoundFunction(functions::BuildMenuTree, garage.buildTree)(menu::CarsRoot, &tree);
    BoundFunction(functions::InvokeScreenStringMethod, garage.invokeString)(
        screen, car_ui::ResetBreadcrumbs, nullptr, 1, "0");
    publish(*screen, tree);
    BoundFunction(functions::RefreshMenuScreen, garage.refreshScreen)(screen);
    BoundFunction(functions::DestroyMenuTree, garage.destroyTree)(&tree);
    BoundFunction(functions::SetGarageControls, garage.setControls)(this, 0);
    // Stock empty-list return, 5BC1F0..5BC210. Generic Cancel sets +25 and
    // cancels the parent Cars controller too, eventually entering free roam.
    *Field<bool>(parent, layout::CarsMenuRestored) = true;
    *Field<bool>(this, layout::CarsMenuRestored) = true;
    *Field<bool>(this, layout::FrontendCancelParent) = false;
    *Field<FECarsStateManager*>(this, layout::FrontendTransitionTarget) = parent;
    *Field<unsigned>(this, layout::FrontendTransitionState) = layout::FrontendReturnToParent;
    BoundFunction(functions::ProcessFrontendTransitions, garage.processTransitions)(this);
    // The transition may release this controller. Do not access it afterward.
}

std::uintptr_t FEMyCarsStateManager::Select(unsigned id, unsigned a, unsigned b)
{
    return functions::SelectMyCars(this, id, a, b);
}
} // namespace NFSMODSDK::UC08
