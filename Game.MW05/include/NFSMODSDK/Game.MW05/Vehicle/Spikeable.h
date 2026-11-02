#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
class IVehicle;

class ISpikeable final
{
public:
    static ISpikeable Find(const IVehicle& vehicle);
    bool ReadTireDamage(unsigned wheel, unsigned char& state) const;
    // False means unavailable, not repaired. Reads all four wheels.
    bool ReadDamageMask(unsigned& mask) const;
    bool HasDamagedTires() const;

private:
    explicit ISpikeable(native::ISpikeable* object) :
        m_object(object)
    {
    }

    native::ISpikeable* m_object;
};
} // namespace NFSMODSDK::MW05
