#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class CollisionEvent final
{
public:
    explicit CollisionEvent(const native::CollisionEvent* event) :
        m_event(event)
    {
    }

    bool ReadParticipants(std::uint32_t& first, std::uint32_t& second) const;

private:
    const native::CollisionEvent* m_event;
};

class TireDamageEvent final
{
public:
    explicit TireDamageEvent(const native::TireDamageEvent* event) :
        m_event(event)
    {
    }

    bool ReadSimableHandle(std::uint32_t& handle) const;

private:
    const native::TireDamageEvent* m_event;
};
} // namespace NFSMODSDK::MW05
