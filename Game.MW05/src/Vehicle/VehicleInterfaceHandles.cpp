#include <NFSMODSDK/Game.MW05/Vehicle/VehicleInterfaceHandles.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>

namespace NFSMODSDK::MW05
{
namespace
{
native::InterfaceHandle* ResolveHandle(std::uintptr_t address)
{
    using GetHandle = native::InterfaceHandle*(NFSMOD_CDECL*)();
    const auto get = GameMemory::GetRebasedFunction<GetHandle>(address);
    return get ? get() : nullptr;
}
} // namespace

VehicleInterfaceHandles VehicleInterfaceHandles::Resolve()
{
    VehicleInterfaceHandles handles;
    handles.m_pPursuitAI = ResolveHandle(MW05::address::function::GetPursuitAiInterfaceHandle);
    handles.m_pAttachable = ResolveHandle(MW05::address::function::GetAttachableInterfaceHandle);
    handles.m_pPerpetrator = ResolveHandle(MW05::address::function::GetPerpetratorInterfaceHandle);
    return handles;
}

bool VehicleInterfaceHandles::IsValid() const
{
    return m_pPursuitAI && m_pAttachable && m_pPerpetrator;
}
} // namespace NFSMODSDK::MW05
