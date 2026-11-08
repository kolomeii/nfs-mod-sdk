#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
// Borrowed owner of native interfaces. No ownership or layout is reconstructed.
class SimObject final
{
public:
    explicit SimObject(native::SimObject* object) :
        m_object(object)
    {
    }

    native::SimInterface* FindInterface(native::InterfaceHandle* handle) const;

private:
    native::SimObject* m_object;
};
} // namespace NFSMODSDK::MW05
