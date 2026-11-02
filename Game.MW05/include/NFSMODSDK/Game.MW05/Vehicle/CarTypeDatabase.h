#pragma once
#include <cstdint>

namespace NFSMODSDK::MW05
{
class CarTypeDatabase final
{
public:
    static bool Find(std::uint32_t modelHash, int& carType);
};
} // namespace NFSMODSDK::MW05
