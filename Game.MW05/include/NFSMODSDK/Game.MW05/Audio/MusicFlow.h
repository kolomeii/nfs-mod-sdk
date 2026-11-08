#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed native score object. Session/lease/restart policy lives separately.
class MusicFlow final
{
public:
    using StopFunction = void(NFSMOD_THISCALL*)(native::MusicFlow*);

    explicit MusicFlow(native::MusicFlow* object) :
        m_object(object)
    {
    }

    bool IsValid() const;
    int GetMode() const;
    // Resolve and validate the native object before accessing event/control fields.
    std::uint32_t GetCurrentEvent() const;
    std::uint32_t GetPreviousEvent() const;
    void ClearCurrentEvent() const;
    std::int8_t GetControl() const;
    std::int8_t GetPreviousControl() const;
    int GetCurrentSlotState() const;
    bool TryStartPursuitMusic() const;
    bool StartInteractive(std::uint32_t event) const;
    bool StartLicensed(std::uint32_t event) const;
    bool StopInteractive(StopFunction original = nullptr) const;

private:
    native::MusicFlow* m_object;
};
} // namespace NFSMODSDK::MW05
