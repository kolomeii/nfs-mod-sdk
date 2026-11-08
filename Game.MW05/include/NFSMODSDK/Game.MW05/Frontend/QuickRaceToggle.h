#pragma once
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed toggle created by CMenuControls::AddMenuToggle and owned by the native
// screen. CMenuControls validates and retains its replacement vtable for the game lifetime.
class QuickRaceToggle final
{
public:
    explicit QuickRaceToggle(void* object) :
        m_object(object)
    {
    }

    bool IsValid() const;
    void MarkChanged() const;
    void SetText(const char* label, const char* value) const;

private:
    void* m_object;
};
} // namespace NFSMODSDK::MW05
