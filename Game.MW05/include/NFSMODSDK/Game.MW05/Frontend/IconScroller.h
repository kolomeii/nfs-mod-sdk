#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Frontend/IconOption.h>
#include <NFSMODSDK/Game.MW05/Frontend/FEText.h>

namespace NFSMODSDK::MW05
{
// Borrowed controller; options remain owned by the native menu.
class IconScroller final
{
public:
    explicit IconScroller(native::IconScroller* object) :
        m_object(object)
    {
    }

    IconOption GetCurrentOption() const;
    CFEText GetPrimaryText() const;
    bool IsAcceptEnabled() const;
    IconOption FindOptionByIconHash(std::uint32_t hash, std::uint32_t limit) const;
    static IconOption FindFrom(IconOption start, std::uint32_t hash, std::uint32_t limit);
    FEObject AddOption(IconOption option) const;
    static bool PlaceAfter(IconOption item, IconOption anchor, std::uint32_t limit);

private:
    native::IconScroller* m_object;
};
} // namespace NFSMODSDK::MW05
