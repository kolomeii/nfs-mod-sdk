#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>
#include <NFSMODSDK/Game.UC08/NativeClasses.h>

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>

namespace NFSMODSDK::UC08
{

void FE::FECars::SetHeat(float heat)
{
    BoundFunction(functions::SetCarHeat, GetExecutableBindings().setCarHeat)(this, heat);
}

void FE::FECars::HideHeatMeter()
{
    SetStatsVisibility(car_ui::HideHeatMeter);
}

void FE::FECars::SetStatsVisibility(const char* method)
{
    const auto& bindings = GetExecutableBindings();
    auto* manager = ReadMemory<void*>(reinterpret_cast<const void*>(Rebase(bindings.feManagerSingleton)));
    if (manager)
    {
        if (auto* screen = BoundFunction(functions::FindScreen, bindings.findScreen)(manager, car_ui::StatsScreen))
        {
            BoundFunction(functions::InvokeScreenMethod, bindings.invokeScreenMethod)(screen, method, nullptr, 0);
        }
    }
}

void* FETreeDataNode::GetNativeVtable()
{
    return reinterpret_cast<void*>(Rebase(GetExecutableBindings().treeNodeVtable));
}

unsigned FE::FEPauseStateManager::GetTreeId() const
{
    return ReadMemory<unsigned>(Field<unsigned>(this, layout::PauseTreeId), CarRecord::InvalidHandle);
}

TreeLink* FE::FEExpandingTreeLevel::GetRows()
{
    auto* rows = Field<TreeLink>(this, layout::TreeLevelRows);
    return IsReadable(rows, sizeof(*rows)) ? rows : nullptr;
}

FE::FEExpandingTreeLevel* FE::FEMainMenu::GetCurrentLevel()
{
    auto* levels = Field<TreeLink>(this, layout::MenuLevels);
    if (!IsReadable(levels, sizeof(*levels)))
    {
        return nullptr;
    }
    auto* first = levels->next;
    if (first == levels || !IsReadable(first, sizeof(*first)))
    {
        return nullptr;
    }
    return reinterpret_cast<FEExpandingTreeLevel*>(reinterpret_cast<unsigned char*>(first) - layout::TreeLevelLink);
}

TreeLink* FE::FEMainMenu::GetCurrentRows()
{
    auto* level = GetCurrentLevel();
    return level ? level->GetRows() : nullptr;
}

std::uintptr_t FE::FEMainMenu::SetTree(TreeLink* list, unsigned flag)
{
    return functions::SetTree(this, list, flag);
}

std::uintptr_t FE::FEMainMenu::ReplaceTree(TreeLink* list, unsigned flag)
{
    return functions::ReplaceTree(this, list, flag);
}

TreeNode* FETreeDataNode::FromLink(TreeLink* link)
{
    if (!IsReadable(link, sizeof(*link)))
    {
        return nullptr;
    }
    auto* node = reinterpret_cast<TreeNode*>(reinterpret_cast<unsigned char*>(link) - layout::TreeNodeLink);
    return IsReadable(node, sizeof(*node)) ? node : nullptr;
}

bool IsValidMenuTree(TreeLink* list)
{
    if (!IsReadable(list, sizeof(*list)))
    {
        return false;
    }
    auto* link = list->next;
    for (unsigned i = 0; i < layout::MaxTreeNodes; ++i)
    {
        if (link == list)
        {
            return true;
        }
        const auto* node = TreeNode::FromLink(link);
        if (!node || !IsReadable(link->next, sizeof(*link)))
        {
            return false;
        }
        link = link->next;
    }
    return link == list;
}

TreeNode* FindTreeNode(TreeLink* list, unsigned id)
{
    if (!IsReadable(list, sizeof(*list)))
    {
        return nullptr;
    }
    auto* link = list->next;
    for (unsigned i = 0; link != list && i < layout::MaxTreeNodes; ++i)
    {
        auto* node = TreeNode::FromLink(link);
        if (!node)
        {
            return nullptr;
        }
        if (node->itemId == id)
        {
            return node;
        }
        link = link->next;
    }
    return nullptr;
}

BorrowedMenuItemRemoval::BorrowedMenuItemRemoval(TreeNode& node) : m_link(&node.link)
{
    m_before = m_link->previous;
    m_after = m_link->next;
    if (!IsReadable(m_before, sizeof(*m_before)) || !IsReadable(m_after, sizeof(*m_after)))
    {
        m_link = nullptr;
        return;
    }
    m_before->next = m_after;
    m_after->previous = m_before;
}

BorrowedMenuItemRemoval::~BorrowedMenuItemRemoval()
{
    if (m_link)
    {
        m_before->next = m_link;
        m_after->previous = m_link;
    }
}
} // namespace NFSMODSDK::UC08
