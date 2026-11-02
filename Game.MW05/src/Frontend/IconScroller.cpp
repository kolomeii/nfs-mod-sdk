#include <NFSMODSDK/Game.MW05/Frontend/IconScroller.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
IconOption IconScroller::GetCurrentOption() const
{
    return IconOption(
        GameMemory::IsReadable(m_object, MW05::layout::IconScrollerCurrentOption + sizeof(void*))
            ? MW05::GetField<native::IconOption*>(m_object, MW05::layout::IconScrollerCurrentOption)
            : nullptr
    );
}

CFEText IconScroller::GetPrimaryText() const
{
    return CFEText(
        GameMemory::IsReadable(m_object, MW05::layout::IconScrollerPrimaryText + sizeof(void*))
            ? MW05::GetField<native::FEText*>(m_object, MW05::layout::IconScrollerPrimaryText)
            : nullptr
    );
}

bool IconScroller::IsAcceptEnabled() const
{
    return GameMemory::IsReadable(m_object, MW05::layout::IconScrollerAcceptEnabled + 1u) && MW05::GetField<std::uint8_t>(
               m_object,
               MW05::layout::IconScrollerAcceptEnabled
           );
}

IconOption IconScroller::FindOptionByIconHash(std::uint32_t nIconHash, std::uint32_t limit) const
{
    return FindFrom(GetCurrentOption(), nIconHash, limit);
}

IconOption IconScroller::FindFrom(IconOption start, std::uint32_t nIconHash, std::uint32_t limit)
{
    native::IconOption* const pCurrent = start.GetNativeObject();
    if (!GameMemory::IsReadable(pCurrent, MW05::layout::IconOptionSize))
    {
        return IconOption();
    }
    if (MW05::GetField<std::uint32_t>(pCurrent, MW05::layout::IconOptionIconHash) == nIconHash)
    {
        return IconOption(pCurrent);
    }

    auto* const pCurrentLink = reinterpret_cast<std::uint8_t*>(pCurrent) + MW05::layout::IconOptionNextLink;
    for (std::size_t nDirection = 0u; nDirection < MW05::layout::IntrusiveListDirectionCount; ++nDirection)
    {
        void* pLink = pCurrentLink;
        for (std::uint32_t nProbe = 0u; nProbe < limit; ++nProbe)
        {
            if (!GameMemory::IsReadable(pLink, MW05::layout::IntrusiveListLinkSize))
            {
                break;
            }
            pLink = MW05::GetField<void*>(pLink, nDirection * sizeof(void*));
            if (pLink == pCurrentLink)
            {
                break;
            }
            if (!GameMemory::IsReadable(pLink, MW05::layout::IntrusiveListLinkSize))
            {
                break;
            }
            auto* const pCandidate = static_cast<std::uint8_t*>(pLink) - MW05::layout::IconOptionNextLink;
            if (GameMemory::IsReadable(pCandidate, MW05::layout::IconOptionSize) && MW05::GetField<std::uint32_t>(
                    pCandidate,
                    MW05::layout::IconOptionIconHash
                ) == nIconHash)
            {
                return IconOption(reinterpret_cast<native::IconOption*>(pCandidate));
            }
        }
    }
    return IconOption();
}

FEObject IconScroller::AddOption(IconOption option) const
{
    using Add = native::FEObject*(NFSMOD_THISCALL*)(native::IconScroller*, native::IconOption*);
    const auto call = GameMemory::GetRebasedFunction<Add>(MW05::address::function::IconScrollerAddOption);
    return FEObject(
        m_object && option.IsValid() && GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(call))
            ? call(m_object, option.GetNativeObject())
            : nullptr
    );
}

bool IconScroller::PlaceAfter(IconOption item, IconOption anchor, std::uint32_t limit)
{
    if (!item.IsValid() || !anchor.IsValid() || item.GetNativeObject() == anchor.GetNativeObject())
    {
        return false;
    }
    auto* const pItemLink = reinterpret_cast<std::uint8_t*>(item.GetNativeObject()) + MW05::layout::IconOptionNextLink;
    auto* const pAnchorLink = reinterpret_cast<std::uint8_t*>(anchor.GetNativeObject()) +
                              MW05::layout::IconOptionNextLink;
    void* const pFirstAfterAnchor = MW05::GetField<void*>(pAnchorLink, MW05::layout::IntrusiveListNext);
    if (pFirstAfterAnchor == pItemLink)
    {
        return true;
    }
    if (!GameMemory::IsReadable(pFirstAfterAnchor, MW05::layout::IntrusiveListLinkSize))
    {
        return false;
    }

    void* const pItemPrevious = MW05::GetField<void*>(pItemLink, sizeof(void*));
    void* const pItemNext = MW05::GetField<void*>(pItemLink, MW05::layout::IntrusiveListNext);
    if (!GameMemory::IsReadable(pItemPrevious, MW05::layout::IntrusiveListLinkSize) || !GameMemory::IsReadable(
            pItemNext,
            MW05::layout::IntrusiveListLinkSize
        ))
    {
        return false;
    }

    // Verify that the appended item is reachable after the anchor and rotate
    // the already-assigned carousel coordinates over the same segment. This
    // preserves one coordinate per logical slot even on controllers which
    // do not recompute +0x14 during their finalization pass.
    bool bItemReachable = false;
    void* pProbeLink = pFirstAfterAnchor;
    for (std::uint32_t nProbe = 0u; nProbe < limit; ++nProbe)
    {
        if (pProbeLink == pItemLink)
        {
            bItemReachable = true;
            break;
        }
        if (!GameMemory::IsReadable(pProbeLink, MW05::layout::IntrusiveListLinkSize) || !GameMemory::IsReadable(
                static_cast<std::uint8_t*>(pProbeLink) - MW05::layout::IconOptionNextLink,
                MW05::layout::IconOptionSize
            ))
        {
            break;
        }
        pProbeLink = MW05::GetField<void*>(pProbeLink, MW05::layout::IntrusiveListNext);
    }
    if (!bItemReachable)
    {
        return false;
    }

    auto* const pFirstOption = static_cast<std::uint8_t*>(pFirstAfterAnchor) - MW05::layout::IconOptionNextLink;
    if (!GameMemory::IsReadable(pFirstOption, MW05::layout::IconOptionSize))
    {
        return false;
    }
    const float fItemPosition = MW05::GetField<float>(pFirstOption, MW05::layout::IconOptionCarouselPosition);
    pProbeLink = pFirstAfterAnchor;
    while (pProbeLink != pItemLink)
    {
        void* const pNextLink = MW05::GetField<void*>(pProbeLink, MW05::layout::IntrusiveListNext);
        auto* const pProbeOption = static_cast<std::uint8_t*>(pProbeLink) - MW05::layout::IconOptionNextLink;
        auto* const pNextOption = static_cast<std::uint8_t*>(pNextLink) - MW05::layout::IconOptionNextLink;
        if (!GameMemory::IsReadable(pProbeOption, MW05::layout::IconOptionSize) || !GameMemory::IsReadable(
                pNextOption,
                MW05::layout::IconOptionSize
            ))
        {
            return false;
        }
        MW05::GetField<float>(pProbeOption, MW05::layout::IconOptionCarouselPosition) = MW05::GetField<float>(
            pNextOption,
            MW05::layout::IconOptionCarouselPosition
        );
        pProbeLink = pNextLink;
    }
    MW05::GetField<float>(item.GetNativeObject(), MW05::layout::IconOptionCarouselPosition) = fItemPosition;

    MW05::GetField<void*>(pItemPrevious, MW05::layout::IntrusiveListNext) = pItemNext;
    MW05::GetField<void*>(pItemNext, sizeof(void*)) = pItemPrevious;
    MW05::GetField<void*>(pAnchorLink, MW05::layout::IntrusiveListNext) = pItemLink;
    MW05::GetField<void*>(pItemLink, sizeof(void*)) = pAnchorLink;
    MW05::GetField<void*>(pItemLink, MW05::layout::IntrusiveListNext) = pFirstAfterAnchor;
    MW05::GetField<void*>(pFirstAfterAnchor, sizeof(void*)) = pItemLink;

    return true;
}
} // namespace NFSMODSDK::MW05
