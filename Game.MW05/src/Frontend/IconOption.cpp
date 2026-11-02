#include <NFSMODSDK/Game.MW05/Frontend/IconOption.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
bool IconOption::IsValid() const
{
    return GameMemory::IsReadable(m_object, MW05::layout::IconOptionSize);
}

bool IconOption::CanActivate() const
{
    return IsValid() && !MW05::GetField<std::uint8_t>(m_object, MW05::layout::IconOptionInputBlocked) && !MW05::GetField<
               std::uint8_t>(m_object, MW05::layout::IconOptionLocked);
}

std::uint32_t IconOption::GetIconHash() const
{
    return IsValid() ? MW05::GetField<std::uint32_t>(m_object, MW05::layout::IconOptionIconHash) : 0u;
}

FEObject IconOption::GetBoundObject() const
{
    return FEObject(
        IsValid() ? MW05::GetField<native::FEObject*>(m_object, MW05::layout::IconOptionBoundObject) : nullptr
    );
}

void IconOption::SetIconHash(std::uint32_t hash) const
{
    if (IsValid())
    {
        MW05::GetField<std::uint32_t>(m_object, MW05::layout::IconOptionIconHash) = hash;
    }
}

void IconOption::SetLabelHash(std::uint32_t hash) const
{
    if (IsValid())
    {
        MW05::GetField<std::uint32_t>(m_object, MW05::layout::IconOptionLabelHash) = hash;
    }
}

void IconOption::SetAuxiliaryHash(std::uint32_t hash) const
{
    if (IsValid())
    {
        MW05::GetField<std::uint32_t>(m_object, MW05::layout::IconOptionAuxiliaryHash) = hash;
    }
}
} // namespace NFSMODSDK::MW05
