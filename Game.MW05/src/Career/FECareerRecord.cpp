#include <NFSMODSDK/Game.MW05/Career/FECareerRecord.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
bool FECareerRecord::IsFree() const
{
    return GameMemory::IsReadable(m_object, 1) && MW05::GetField<std::uint8_t>(m_object, 0) ==
           MW05::car_record::InvalidIndex;
}
} // namespace NFSMODSDK::MW05
