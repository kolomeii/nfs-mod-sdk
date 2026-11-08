#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
class IVehicle;

// Borrowed interface, distinct from IRigidBody. No native layout is declared.
class IRigidVehicle final
{
public:
    explicit IRigidVehicle(native::IRigidVehicle* object) :
        m_object(object)
    {
    }

    static IRigidVehicle Find(const IVehicle& vehicle);

    native::IRigidVehicle* GetNativeObject() const
    {
        return m_object;
    }

    bool ReadInvulnerability(int& state) const;

private:
    native::IRigidVehicle* m_object;
};
} // namespace NFSMODSDK::MW05
