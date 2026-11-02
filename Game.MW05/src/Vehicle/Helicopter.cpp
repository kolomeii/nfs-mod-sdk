#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Vehicle/Helicopter.h>
#include <NFSMODSDK/Game.MW05/Pursuit/Perpetrator.h>

namespace NFSMODSDK::MW05
{
native::Attrib::Gen::pursuitlevels* CHelicopter::ResolveTargetLevelProfile(native::IPerpetrator* target)
{
    return MW05::IPerpetrator(target).GetLevelProfile();
}
}
