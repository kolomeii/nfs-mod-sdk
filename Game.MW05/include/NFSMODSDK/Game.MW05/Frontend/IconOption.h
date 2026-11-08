#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Frontend/FEObject.h>

namespace NFSMODSDK::MW05
{
class IconOption final
{
public:
    explicit IconOption(native::IconOption* object = nullptr) :
        m_object(object)
    {
    }

    native::IconOption* GetNativeObject() const
    {
        return m_object;
    }

    bool IsValid() const;
    bool CanActivate() const;
    std::uint32_t GetIconHash() const;
    FEObject GetBoundObject() const;
    void SetIconHash(std::uint32_t hash) const;
    void SetLabelHash(std::uint32_t hash) const;
    void SetAuxiliaryHash(std::uint32_t hash) const;

private:
    native::IconOption* m_object;
};
} // namespace NFSMODSDK::MW05
