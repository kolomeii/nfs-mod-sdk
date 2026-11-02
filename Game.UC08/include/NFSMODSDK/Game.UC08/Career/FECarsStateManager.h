#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/Career/DALManager.h>

namespace NFSMODSDK::UC08
{
class FECarsStateManager
{
public:
    static FECarsStateManager* GetInstance();
    std::uintptr_t Initialize();
    std::uintptr_t Destroy(unsigned flags);
    std::uintptr_t Select(unsigned id, unsigned a, unsigned b);
};
class FECarLotStateManager
{
public:
    std::uintptr_t Initialize();
    std::uintptr_t Select(unsigned id, unsigned a, unsigned b);
};
class FEMyCarsStateManager
{
public:
    bool IsOwnedGarage() const;
    unsigned GetSelectedCarHandle() const;
    bool IsRemovalConfirmation() const;
    void Sell();
    std::uintptr_t OnDialogResult(unsigned result);
    std::uintptr_t Initialize();
    std::uintptr_t Select(unsigned id, unsigned a, unsigned b);
    std::uintptr_t SelectRow(unsigned index);
    std::uintptr_t ActivateRow(unsigned index);
    std::uintptr_t Refresh(unsigned result, unsigned visible);
    void ReturnToCarsMenu(void (*publish)(FE::FEMainMenu&, NFSMODSDK::UC08::TreeLink&));
};
} // namespace NFSMODSDK::UC08
