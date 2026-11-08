#include <NFSMODSDK/Game.MW05/World/GameRandom.h>
#include <NFSMODSDK/Game.MW05/World/GameRandomAbi.h>
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
bool GameRandom::IsAvailable()
{
    return GameMemory::MatchesCode(MW05::abi::Random::Integer, MW05::abi::Random::IntegerSignature);
}

unsigned GameRandom::GenerateBelow(unsigned upperBound)
{
    return GameMemory::GetRebasedFunction<unsigned(NFSMOD_CDECL*)(unsigned)>(MW05::abi::Random::Integer)(upperBound);
}
} // namespace NFSMODSDK::MW05
