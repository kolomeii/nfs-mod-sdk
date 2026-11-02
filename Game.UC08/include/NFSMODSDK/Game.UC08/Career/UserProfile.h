#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/Career/PlayerCarDatabase.h>

namespace NFSMODSDK::UC08
{
namespace Database
{
class UserProfile
{
public:
    static UserProfile* GetInstance();
    FEPlayerCarDB* GetCarDB();
    // Persistent career selection; independent of DAL's temporary showroom override.
    unsigned GetActiveCar();
    unsigned RepairActiveCar(unsigned preferredHandle = NFSMODSDK::UC08::CarRecord::InvalidHandle);
};
} // namespace Database
} // namespace NFSMODSDK::UC08
