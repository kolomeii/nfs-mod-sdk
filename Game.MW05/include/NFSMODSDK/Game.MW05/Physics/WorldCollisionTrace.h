#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Core/Vector3.h>
#include <cstdint>
#include <cstddef>
#include <NFSMODSDK/Game.MW05/Physics/WorldCollision.h>

namespace NFSMODSDK::MW05
{
using MW05::CollisionSegment;
using MW05::WorldCollisionQuery;
using MW05::WorldCollisionResult;

// Native query contains exclusion mask and flags. Hit layout stays opaque.
// Borrowed instances are only valid for the current synchronous call.
class WorldCollisionTrace final
{
public:
    explicit WorldCollisionTrace(WorldCollisionQuery* query) :
        m_query(query)
    {
    }

    std::uint32_t GetExclusionMask() const;
    void SetExclusionMask(std::uint32_t mask) const;
    int Execute(CollisionSegment* segment, WorldCollisionResult* result, int flags) const;
    static bool IsSupported();
    // Owns scratch storage for one call. Coordinates are physics-space, Y up.
    // -1 indicates invalid input or unsupported native code, 0 no collision.
    static int Trace(const Vector3& from, const Vector3& to, std::uint32_t exclusions, std::uint32_t flags, int mode);

private:
    WorldCollisionQuery* m_query;
};
} // namespace NFSMODSDK::MW05
