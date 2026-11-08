#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class IconScrollerController final
{
public:
    explicit IconScrollerController(native::IconScrollerController* object) :
        m_object(object)
    {
    }

    static IconScrollerController CreateFromScreen(native::IconScroller* screen);

    native::IconScrollerController* GetNativeObject() const
    {
        return m_object;
    }

    native::IconScroller* GetScreen() const;
    bool ReadCurrentIndex(std::uint32_t& index) const;

private:
    native::IconScrollerController* m_object;
};
} // namespace NFSMODSDK::MW05
