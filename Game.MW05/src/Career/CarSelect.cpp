#include <NFSMODSDK/Game.MW05/Career/CarSelect.h>
#include <NFSMODSDK/Game.MW05/Frontend/MenuFunctionsAbi.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
bool CarSelectIterator::ReadNext(CarSelectEntry& entry)
{
    if (!m_remaining || m_next == m_sentinel || !GameMemory::IsReadable(m_next, sizeof(MW05::CarSelectNode)))
    {
        m_remaining = 0;
        return false;
    }
    const auto* node = static_cast<const MW05::CarSelectNode*>(m_next);
    entry = {node->key, node->locked != 0};
    m_next = node->next;
    --m_remaining;
    return true;
}

void CarSelectList::Append(MW05::CarSelectNode* node) const
{
    auto* sentinel = m_sentinel;
    node->previous = sentinel->previous;
    node->next = sentinel;
    sentinel->previous->next = node;
    sentinel->previous = node;
}

void CarSelectList::Clear() const
{
    auto* sentinel = m_sentinel;
    using Free = void(NFSMOD_CDECL*)(MW05::CarSelectNode*);
    const auto free = GameMemory::GetRebasedFunction<Free>(MW05::address::function::FreeCarSelectNode);
    while (sentinel->next != sentinel)
    {
        MW05::CarSelectNode* node = sentinel->next;
        sentinel->next = node->next;
        node->next->previous = sentinel;
        free(node);
    }
}

CarSelectIterator CarSelectList::GetEntries(std::size_t limit) const
{
    CarSelectIterator result;
    result.m_sentinel = m_sentinel;
    result.m_next = m_sentinel->next;
    result.m_remaining = limit;
    return result;
}

const char* CarSelect::GetPackageName() const
{
    if (!GameMemory::IsReadable(m_screen, MW05::layout::CarSelectSize))
    {
        return nullptr;
    }
    const auto* name = MW05::GetField<const char*>(m_screen, MW05::layout::FrontendScreenPackageName);
    if (!GameMemory::IsReadable(name, sizeof("Car_Select.fng")))
    {
        return nullptr;
    }
    return lstrcmpiA(name, "Car_Select.fng") == 0 ? name : nullptr;
}

std::uint32_t CarSelect::GetSelectedKey() const
{
    if (!GetPackageName())
    {
        return MW05::car_record::InvalidKey;
    }
    const auto* node = MW05::GetField<MW05::CarSelectNode*>(m_screen, MW05::layout::CarSelectSelectedNode);
    return GameMemory::IsReadable(node, sizeof(MW05::CarSelectNode)) ? node->key : MW05::car_record::InvalidKey;
}

CarSelectIterator CarSelect::GetEntries() const
{
    CarSelectIterator result;
    if (!GetPackageName())
    {
        return result;
    }
    auto* sentinel = reinterpret_cast<MW05::CarSelectNode*>(
        static_cast<std::uint8_t*>(m_screen) + MW05::layout::CarSelectList);
    return CarSelectList(sentinel).GetEntries(MW05::layout::FEPlayerCarRecordCount);
}

bool CarSelect::SetSelectedLocked(bool locked) const
{
    if (!GetPackageName())
    {
        return false;
    }
    auto* node = MW05::GetField<MW05::CarSelectNode*>(m_screen, MW05::layout::CarSelectSelectedNode);
    if (!GameMemory::IsReadable(node, sizeof(MW05::CarSelectNode)))
    {
        return false;
    }
    // UIQRCarSelect::Refresh consumes node +0x0C at 0x7ADD3A.
    node->locked = locked;
    return true;
}

void CarSelect::RestoreSelection(std::size_t count) const
{
    auto& selection = MW05::GetField<int>(m_screen, MW05::layout::CarSelectSelectionIndex);
    if (selection < 0 || static_cast<std::size_t>(selection) >= count)
    {
        selection = 0;
    }
    if (count)
    {
        using Select = void(NFSMOD_THISCALL*)(void*, int);
        GameMemory::GetRebasedFunction<Select>(MW05::address::function::SelectCarSelectIndex)(m_screen, selection);
    }
}
bool CarSelect::ReplaceCatalog(
    const CarSelectEntry* entries, std::size_t count) const
{
    if (!GetPackageName() || (!entries && count))
    {
        return false;
    }
    MW05::CarSelectNode pending{};
    pending.next = &pending;
    pending.previous = &pending;
    const auto pendingList = CarSelectList(&pending);
    bool ready = true;
    for (std::size_t i = 0; i < count; ++i)
    {
        auto* node = static_cast<MW05::CarSelectNode*>(MW05::abi::menu_functions::AllocateCarSelectNode(sizeof(MW05::CarSelectNode)));
        if (!node)
        {
            ready = false;
            break;
        }
        *node = {};
        node->key = entries[i].key;
        node->locked = entries[i].locked;
        pendingList.Append(node);
    }
    auto* sentinel =
        reinterpret_cast<MW05::CarSelectNode*>(static_cast<std::uint8_t*>(m_screen) + MW05::layout::CarSelectList);
    const auto catalog = CarSelectList(sentinel);
    catalog.Clear();
    MW05::GetField<void*>(m_screen, MW05::layout::CarSelectSelectedNode) = nullptr;
    if (!ready)
    {
        pendingList.Clear();
        return false;
    }
    while (pending.next != &pending)
    {
        MW05::CarSelectNode* node = pending.next;
        pending.next = node->next;
        node->next->previous = &pending;
        catalog.Append(node);
    }
    return true;
}

} // namespace NFSMODSDK::MW05
