#include <NFSMODSDK/Game.MW05/Frontend/QuickRaceToggle.h>
#include <NFSMODSDK/Game.MW05/Frontend/QuickRaceOptionsAbi.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/Frontend/FEText.h>

namespace NFSMODSDK::MW05
{
namespace qr = MW05::abi::quick_race_options;

namespace
{
template <class T>
T ResolveNativeAddress(std::uintptr_t address)
{
    return reinterpret_cast<T>(GameMemory::Rebase(address));
}

void SetLiteral(void* node, const char* text)
{
    const CFEText label(static_cast<native::FEText*>(node));
    if (label.IsValid() && text)
    {
        ResolveNativeAddress<void(NFSMOD_CDECL*)(void*, std::uint32_t)>(qr::SetTextLanguageHash)(node, 0u);
        label.SetText(text);
    }
}
} // namespace

bool QuickRaceToggle::IsValid() const
{
    return GameMemory::IsReadable(m_object, qr::ToggleSize);
}

void QuickRaceToggle::MarkChanged() const
{
    MW05::GetField<std::uint8_t>(m_object, qr::Changed) = 1u;
}

void QuickRaceToggle::SetText(const char* label, const char* value) const
{
    SetLiteral(MW05::GetField<void*>(m_object, qr::Label), label);
    SetLiteral(MW05::GetField<void*>(m_object, qr::Value), value);
}
} // namespace NFSMODSDK::MW05
