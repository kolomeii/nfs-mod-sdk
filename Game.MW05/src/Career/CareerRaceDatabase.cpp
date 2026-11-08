#include <NFSMODSDK/Game.MW05/Career/CareerRaceDatabase.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/AudioObjects.h>
#include <NFSMODSDK/Game.MW05/Career/CareerRaceAbi.h>
#include <NFSMODSDK/Game.MW05/Career/MilestoneMenuAbi.h>
#include <NFSMODSDK/Game.MW05/Race/RaceParameters.h>
#include <NFSMODSDK/Game.MW05/Race/RaceStatus.h>

#include <cstring>

namespace NFSMODSDK::MW05
{
using CareerRaceProfile = MW05::abi::CareerRace;
using Profile = MW05::abi::CareerRace;
using Menu = MW05::abi::MilestoneMenu;

CareerRaceDatabase CareerRaceDatabase::Get()
{
    CareerRaceDatabase database;
    auto** slot = reinterpret_cast<native::CareerRaceDatabase**>(GameMemory::Rebase(CareerRaceProfile::Database));
    if (GameMemory::IsReadable(slot))
    {
        database.m_database = *slot;
    }
    return database;
}

GRaceBin CareerRaceDatabase::FindBin(unsigned number) const
{
    if (!GameMemory::IsReadable(m_database, Profile::DatabaseBinsExtent) || !GameMemory::MatchesCode(
            Menu::FindBin,
            Menu::FindBinSignature
        ))
    {
        return GRaceBin{};
    }
    using FindBin = native::GRaceBin*(NFSMOD_THISCALL*)(native::CareerRaceDatabase*, unsigned);
    return GRaceBin(GameMemory::GetRebasedFunction<FindBin>(Menu::FindBin)(m_database, number));
}

GRaceBin CareerRaceDatabase::FindBinForEvent(native::GRaceParameters* parameters) const
{
    if (!GameMemory::IsReadable(parameters, Profile::ParametersParent + sizeof(void*)))
    {
        return GRaceBin{};
    }
    if (!GameMemory::IsReadable(m_database, Profile::DatabaseBinsExtent))
    {
        return GRaceBin{};
    }
    const auto count = MW05::GetField<std::uint32_t>(m_database, Profile::BinCount);
    auto* bins = MW05::GetField<std::uint8_t*>(m_database, Profile::Bins);
    const auto* parent = MW05::GetField<void*>(parameters, Profile::ParametersParent);
    if (!parent || !count || count > Profile::MaximumBins || !GameMemory::IsReadable(bins, count * Profile::BinSize))
    {
        return GRaceBin{};
    }
    for (std::uint32_t i = 0; i < count; ++i)
    {
        auto* bin = bins + i * Profile::BinSize;
        if (MW05::GetField<void*>(bin, Profile::BinParent) == parent)
        {
            return GRaceBin(reinterpret_cast<native::GRaceBin*>(bin));
        }
    }
    return GRaceBin{};
}

bool CareerRaceDatabase::CanRecordRaceResult(std::uint32_t eventKey) const
{
    const native::CareerRaceRecord* records = nullptr;
    std::uint32_t count = 0;
    if (!eventKey || !HasResultRecorder() || !ReadRecords(records, count))
    {
        return false;
    }
    for (std::uint32_t i = 0; i < count; ++i)
    {
        const auto key = RecordAt(records, i).GetEventKey();
        if (!key || key == eventKey)
        {
            return true;
        }
    }
    return false;
}

RaceResultReadStatus CareerRaceDatabase::ReadRaceResult(std::uint32_t eventKey, RaceResultSnapshot& result) const
{
    result = {};
    const native::CareerRaceRecord* records = nullptr;
    std::uint32_t count = 0;
    if (!ReadRecords(records, count))
    {
        return RaceResultReadStatus::Unavailable;
    }
    if (!eventKey)
    {
        return RaceResultReadStatus::NotFound;
    }
    // Native query 5DCA93 creates missing records. Inspect the table directly.
    for (std::uint32_t i = 0; i < count; ++i)
    {
        const auto record = RecordAt(records, i);
        const auto key = record.GetEventKey();
        if (key == eventKey)
        {
            result = {key, record.HasWon()};
            return RaceResultReadStatus::Found;
        }
        if (!key)
        {
            break;
        }
    }
    return RaceResultReadStatus::NotFound;
}

bool CareerRaceDatabase::EnumerateRaceResults(std::vector<RaceResultSnapshot>& results) const
{
    results.clear();
    const native::CareerRaceRecord* records = nullptr;
    std::uint32_t count = 0;
    if (!ReadRecords(records, count))
    {
        return false;
    }
    for (std::uint32_t i = 0; i < count; ++i)
    {
        const auto record = RecordAt(records, i);
        if (record.IsEmpty())
        {
            break;
        }
        results.push_back({record.GetEventKey(), record.HasWon()});
    }
    return true;
}

bool CareerRaceDatabase::HasWonRace(std::uint32_t eventKey) const
{
    RaceResultSnapshot result;
    return ReadRaceResult(eventKey, result) == RaceResultReadStatus::Found && result.won;
}

bool CareerRaceDatabase::RecordCurrentRaceResult(std::uint32_t expectedEventKey, bool won) const
{
    if (!CanRecordRaceResult(expectedEventKey) || GRaceParameters(GRaceStatus::Get().GetParameters()).
        GetEventKey() != expectedEventKey)
    {
        return false;
    }
    using RecordResult = void(NFSMOD_THISCALL*)(native::CareerRaceDatabase*, bool);
    reinterpret_cast<RecordResult>(GameMemory::Rebase(CareerRaceProfile::RecordResult))(m_database, won);
    return true;
}

bool CareerRaceDatabase::ReadRecords(const native::CareerRaceRecord*& records, std::uint32_t& count) const
{
    records = nullptr;
    count = 0;
    if (!GameMemory::IsReadable(m_database, CareerRaceProfile::DatabaseExtent))
    {
        return false;
    }
    count = MW05::GetField<std::uint32_t>(m_database, CareerRaceProfile::RecordCount);
    records = MW05::GetField<const native::CareerRaceRecord*>(m_database, CareerRaceProfile::Records);
    return count && count <= CareerRaceProfile::MaximumRecords && GameMemory::IsReadable(
               records,
               count * CareerRaceProfile::RecordSize
           );
}

CareerRaceRecord CareerRaceDatabase::RecordAt(const native::CareerRaceRecord* records, std::uint32_t index)
{
    return CareerRaceRecord(
        reinterpret_cast<const native::CareerRaceRecord*>(
            reinterpret_cast<const std::uint8_t*>(records) + index * CareerRaceProfile::RecordSize)
    );
}

bool CareerRaceDatabase::HasResultRecorder() const
{
    const auto* code = reinterpret_cast<const void*>(GameMemory::Rebase(CareerRaceProfile::RecordResult));
    return GameMemory::IsExecutableAddress(code) && GameMemory::IsReadable(
               code,
               sizeof(CareerRaceProfile::RecordResultSignature)
           ) && std::memcmp(code, CareerRaceProfile::RecordResultSignature, sizeof(CareerRaceProfile::RecordResultSignature)) == 0;
}
} // namespace NFSMODSDK::MW05
