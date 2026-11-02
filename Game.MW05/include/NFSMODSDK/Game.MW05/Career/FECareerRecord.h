#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
class FECareerRecord final
{
public:
    explicit FECareerRecord(const native::FECareerRecord* object) :
        m_object(object)
    {
    }

    bool IsFree() const;

private:
    const native::FECareerRecord* m_object;
};
} // namespace NFSMODSDK::MW05
