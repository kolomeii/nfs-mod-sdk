#pragma once

#include <NFSMODSDK/Game.MW05/Common.h>

#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed native race definition. Does not own race lifecycle or placement.
class GRaceParameters final
{
public:
    explicit GRaceParameters(native::GRaceParameters* object = nullptr) :
        m_object(object)
    {
    }

    bool IsValid() const;
    int GetRaceType() const;
    float GetMaximumHeatLevel() const;
    std::uint32_t GetCashReward() const;
    // Career event key and script activity key are different identities.
    std::uint32_t GetEventKey() const;
    std::uint32_t GetActivityKey() const;

private:
    native::GRaceParameters* m_object = nullptr;
};
} // namespace NFSMODSDK::MW05
