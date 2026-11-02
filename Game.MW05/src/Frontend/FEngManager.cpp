#include <NFSMODSDK/Game.MW05/Frontend/FEngManager.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
FEngManager FEngManager::Get()
{
    auto** slot = reinterpret_cast<native::FEngManager**>(GameMemory::Rebase(MW05::address::global::FEngManager));
    if (!GameMemory::IsReadable(slot) || !GameMemory::IsReadable(*slot))
    {
        return FEngManager(nullptr);
    }
    return FEngManager(GameMemory::IsReadable(MW05::GetField<void*>(*slot, 0u)) ? *slot : nullptr);
}

FEPackage FEngManager::FindPackage(const char* name) const
{
    using Find = native::FEPackage*(NFSMOD_THISCALL*)(native::FEngManager*, const char*);
    const auto find = GameMemory::GetRebasedFunction<Find>(MW05::address::function::FEngFindPackage);
    return FEPackage(
        m_manager && name && GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(find))
            ? find(m_manager, name)
            : nullptr
    );
}
} // namespace NFSMODSDK::MW05
