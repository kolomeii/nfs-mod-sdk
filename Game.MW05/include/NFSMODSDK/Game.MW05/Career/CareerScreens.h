#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed views; screen lifetime/extent is checked by the native menu callback.
class BountyOption final
{
public:
    explicit BountyOption(native::BountyOption* object) :
        m_object(object)
    {
    }

    bool IsValid() const;
    bool IsLocked() const;
    unsigned GetEventIndex() const;

private:
    native::BountyOption* m_object;
};

class BountyScreen final
{
public:
    explicit BountyScreen(native::BountyScreen* object) :
        m_object(object)
    {
    }

    BountyOption GetSelectedOption() const;
    const char* GetPackageName() const;

private:
    native::BountyScreen* m_object;
};

class ReputationOverview final
{
public:
    explicit ReputationOverview(native::ReputationOverview* object) :
        m_object(object)
    {
    }

    void SetChallengeEligibility(bool eligible) const;
    const char* GetPackageName() const;

private:
    native::ReputationOverview* m_object;
};
} // namespace NFSMODSDK::MW05
