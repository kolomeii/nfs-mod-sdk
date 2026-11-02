#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Requires a live screen callback and validated menu entrypoints.
// These views borrow native base options. They do not claim the extra fields
// of milestone/bounty-specific options or own an option after AddOption.
class GridMenuOption final
{
public:
    explicit GridMenuOption(native::GridMenuOption* object = nullptr) :
        m_object(object)
    {
    }

    native::GridMenuOption* GetNativeObject() const
    {
        return m_object;
    }

private:
    native::GridMenuOption* m_object;
};

class GridMenu final
{
public:
    explicit GridMenu(native::GridMenu* object) :
        m_object(object)
    {
    }

    GridMenuOption GetOption(unsigned index) const;
    void Clear() const;
    void Refresh() const;
    void AddOption(GridMenuOption option) const;
    void Select(int index) const;

private:
    native::GridMenu* m_object;
};
} // namespace NFSMODSDK::MW05
