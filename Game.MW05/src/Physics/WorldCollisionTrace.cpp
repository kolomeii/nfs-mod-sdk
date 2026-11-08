#include <NFSMODSDK/Game.MW05/Physics/WorldCollisionTrace.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>
#include <cmath>

namespace NFSMODSDK::MW05
{
std::uint32_t WorldCollisionTrace::GetExclusionMask() const
{
    return m_query->exclusions;
}

void WorldCollisionTrace::SetExclusionMask(std::uint32_t mask) const
{
    m_query->exclusions = mask;
}

int WorldCollisionTrace::Execute(CollisionSegment* segment, WorldCollisionResult* result, int flags) const
{
    using Query = int(NFSMOD_THISCALL*)(WorldCollisionQuery*, CollisionSegment*, WorldCollisionResult*, int);
    return GameMemory::GetRebasedFunction<Query>(MW05::address::function::QueryWorldCollision)(
        m_query,
        segment,
        result,
        flags
    );
}

bool WorldCollisionTrace::IsSupported()
{
    return GameMemory::MatchesCode(MW05::address::function::QueryWorldCollision, MW05::profile::kExpectedQueryWorldCollision);
}

int WorldCollisionTrace::Trace(
    const Vector3& from,
    const Vector3& to,
    std::uint32_t exclusions,
    std::uint32_t flags,
    int mode
)
{
    if (!IsSupported())
    {
        return -1;
    }
    CollisionSegment segment{{from.x, from.y, from.z, 0.0f, to.x, to.y, to.z, 0.0f}};
    for (float coordinate : segment.coordinates)
    {
        if (!std::isfinite(coordinate))
        {
            return -1;
        }
    }
    WorldCollisionQuery query{exclusions, flags};
    WorldCollisionResult result{};
    return WorldCollisionTrace(&query).Execute(&segment, &result, mode);
}
} // namespace NFSMODSDK::MW05
