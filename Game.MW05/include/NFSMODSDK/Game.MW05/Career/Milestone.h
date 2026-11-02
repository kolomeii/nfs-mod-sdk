#pragma once

#include <NFSMODSDK/Game.MW05/Common.h>

#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed GMilestone record, not a police assignment or MilestoneTypeInfo.
// Only the recovered record extent and operations are exposed; no ownership.
class GMilestone final
{
public:
    using NativeType = native::GMilestone;

    explicit GMilestone(NativeType* object = nullptr) :
        m_object(object)
    {
    }

    bool IsValid() const;
    unsigned GetOpponentBin() const;
    std::uint32_t GetEventKey() const;

private:
    NativeType* m_object = nullptr;
};
} // namespace NFSMODSDK::MW05
