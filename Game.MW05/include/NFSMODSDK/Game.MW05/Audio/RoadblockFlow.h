#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed native flow; resolve from SoundAI for each synchronous operation.
class RoadblockFlow final
{
public:
    explicit RoadblockFlow(native::RoadblockFlow* object) :
        m_object(object)
    {
    }

    bool IsReadable() const;
    bool CanUpdate() const;
    std::uint32_t GetFlags() const;
    void MarkRequestReported() const; // Requires CanUpdate(); preserves other native flags.
    void Update() const; // Requires CanUpdate() before the operation.
private:
    native::RoadblockFlow* m_object;
};

class StrategyFlow final
{
public:
    explicit StrategyFlow(native::StrategyFlow* object) :
        m_object(object)
    {
    }

    bool ReadStage(int& stage) const;

private:
    native::StrategyFlow* m_object;
};
} // namespace NFSMODSDK::MW05
