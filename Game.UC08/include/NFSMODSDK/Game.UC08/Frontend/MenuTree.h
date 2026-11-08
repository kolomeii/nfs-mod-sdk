#pragma once

#include <NFSMODSDK/Game.UC08/Layouts.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08
{
struct TreeLink
{
    TreeLink* next;
    TreeLink* previous;
};


struct FETreeDataNode
{
    static void* GetNativeVtable();
    static FETreeDataNode* FromLink(NFSMODSDK::UC08::TreeLink* link);
    void* vtable;
    NFSMODSDK::UC08::TreeLink link;
    float value;
    std::uint32_t labelHash;
    std::uint32_t style;
    std::uint32_t itemId;
    std::uint32_t field1c;
    const char* label;
    const char* field24;
    bool enabled;
    unsigned char padding[3];
};

using TreeNode = FETreeDataNode;

#ifdef _WIN32
static_assert(sizeof(void*) == 4);
static_assert(sizeof(TreeNode) == layout::TreeNodeSize);
static_assert(offsetof(TreeNode, link) == layout::TreeNodeLink);
static_assert(offsetof(TreeNode, itemId) == layout::TreeNodeItemId);
static_assert(offsetof(TreeNode, label) == layout::TreeNodeLabel);
#endif

// Only borrowed while SetMenuTree synchronously copies the source nodes.
// Unlink before the game's source-list destructor can see this stack object.
class BorrowedMenuItem final
{
public:
    BorrowedMenuItem(TreeLink& after, std::uint32_t id, const char* label, void* vtable = nullptr)
    {
        m_node.vtable = vtable ? vtable : FETreeDataNode::GetNativeVtable();
        m_node.itemId = id;
        m_node.label = label;
        m_node.enabled = true;
        m_node.link.next = after.next;
        m_node.link.previous = &after;
        after.next->previous = &m_node.link;
        after.next = &m_node.link;
    }
    ~BorrowedMenuItem()
    {
        m_node.link.previous->next = m_node.link.next;
        m_node.link.next->previous = m_node.link.previous;
    }
    BorrowedMenuItem(const BorrowedMenuItem&) = delete;
    BorrowedMenuItem& operator=(const BorrowedMenuItem&) = delete;

private:
    TreeNode m_node{};
};

// Restore the borrowed source list after synchronous publication.
class BorrowedMenuItemRemoval final
{
public:
    explicit BorrowedMenuItemRemoval(TreeNode& node);
    ~BorrowedMenuItemRemoval();
    BorrowedMenuItemRemoval(const BorrowedMenuItemRemoval&) = delete;
    BorrowedMenuItemRemoval& operator=(const BorrowedMenuItemRemoval&) = delete;
    bool IsActive() const
    {
        return m_link != nullptr;
    }

private:
    TreeLink* m_link;
    TreeLink* m_before;
    TreeLink* m_after;
};
} // namespace NFSMODSDK::UC08
