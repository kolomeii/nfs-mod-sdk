#include <NFSMODSDK/Game.MW05/World/SimObject.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
native::SimInterface* SimObject::FindInterface(native::InterfaceHandle* handle) const
{
    using Find = native::SimInterface*(NFSMOD_THISCALL*)(native::SimObject*, native::InterfaceHandle*);
    const auto find = GameMemory::GetRebasedFunction<Find>(MW05::address::function::FindInterface);
    if (!GameMemory::IsReadable(m_object) || !handle || !GameMemory::IsExecutableAddress(
            reinterpret_cast<const void*>(find)
        ))
    {
        return nullptr;
    }
    return find(m_object, handle);
}
} // namespace NFSMODSDK::MW05
