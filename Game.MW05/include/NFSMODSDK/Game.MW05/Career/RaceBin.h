#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>
#include <vector>

namespace NFSMODSDK::MW05
{
class GRaceBin final
{
public:
    explicit GRaceBin(native::GRaceBin* object = nullptr) :
        m_object(object)
    {
    }

    static GRaceBin Find(unsigned number);
    static GRaceBin FindForEvent(native::GRaceParameters* parameters);
    bool IsValid() const;
    int GetNumber() const;
    bool AreRaceWinsComplete() const;
    bool ReadRaceWins(int& wins) const;
    bool ReadRequiredRaceWins(int& wins) const;
    // Only rival races, not the complete list of ordinary events in this bin.
    bool ReadRivalRaceKeys(std::vector<std::uint32_t>& keys) const;
    unsigned GetRivalRaceCount() const;
    std::uint32_t GetRivalRaceKey(unsigned index) const;

private:
    native::GRaceBin* m_object = nullptr;
};
} // namespace NFSMODSDK::MW05
