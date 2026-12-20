#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/Career/FECarsStateManager.h>

namespace NFSMODSDK::UC08
{
namespace FE
{
class FECars
{
public:
    void SetHeat(float heat);
    void HideHeatMeter();
    void SetStatsVisibility(const char* method);
};
class FEPauseStateManager
{
public:
    unsigned GetTreeId() const;
};
class FEExpandingTreeLevel
{
public:
    NFSMODSDK::UC08::TreeLink* GetRows();
};
class FEMainMenu
{
public:
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
#endif
    using PublishMethod = std::uintptr_t(__thiscall*)(void*, NFSMODSDK::UC08::TreeLink*, unsigned);
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
    std::uintptr_t SetTree(NFSMODSDK::UC08::TreeLink* list, unsigned flag);
    std::uintptr_t ReplaceTree(NFSMODSDK::UC08::TreeLink* list, unsigned flag);
    FEExpandingTreeLevel* GetCurrentLevel();
    NFSMODSDK::UC08::TreeLink* GetCurrentRows();
};
} // namespace FE
// Layout helpers; the game's original names for these containers are unknown.
bool IsValidMenuTree(TreeLink* list);
TreeNode* FindTreeNode(TreeLink* list, unsigned id);
} // namespace NFSMODSDK::UC08
