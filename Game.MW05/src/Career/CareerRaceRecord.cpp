#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Career/CareerRaceRecord.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Career/CareerRaceAbi.h>

namespace NFSMODSDK::MW05
{
std::uint32_t CareerRaceRecord::GetEventKey() const
{
    return MW05::GetField<std::uint32_t>(m_record, MW05::abi::CareerRace::RecordKey);
}

bool CareerRaceRecord::IsEmpty() const
{
    return GetEventKey() == 0;
}

bool CareerRaceRecord::HasWon() const
{
    return (MW05::GetField<std::uint32_t>(m_record, MW05::abi::CareerRace::RecordFlags) & MW05::abi::CareerRace::WonFlag)
           != 0;
}
} // namespace NFSMODSDK::MW05
