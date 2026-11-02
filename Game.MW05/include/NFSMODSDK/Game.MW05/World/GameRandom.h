#pragma once
namespace NFSMODSDK::MW05
{
class GameRandom final
{
public:
    static bool IsAvailable();
    static unsigned GenerateBelow(unsigned upperBound);
};
} // namespace NFSMODSDK::MW05
