#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class CareerRaceRecord final
{
public:
    explicit CareerRaceRecord(const native::CareerRaceRecord* record) :
        m_record(record)
    {
    }

    std::uint32_t GetEventKey() const;
    bool IsEmpty() const;
    bool HasWon() const;

private:
    const native::CareerRaceRecord* m_record;
};
} // namespace NFSMODSDK::MW05
