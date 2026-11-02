#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Non-owning wrapper over a type-2 FEng text object. The node remains owned by
// its active .fng package and must be reacquired after every package transition.
class CFEText final
{
public:
    CFEText() = default;
    explicit CFEText(native::FEText* pNativeText);

    bool IsValid() const;
    native::FEText* GetNativeObject() const;
    bool IsVisible() const;
    bool GetCenter(float& fX, float& fY) const;
    bool SetCenter(float fX, float fY) const;
    static bool SetNamedText(const char* package, std::uint32_t hash, const char* text);
    bool SetText(const char* szText) const;
    bool SetVisible(bool bVisible) const;

private:
    native::FEText* m_pNativeText = nullptr;
};
} // namespace NFSMODSDK::MW05
