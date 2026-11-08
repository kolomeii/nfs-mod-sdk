#include <NFSMODSDK/Game.MW05/Frontend/FEPackage.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
bool FEPackage::IsValid() const
{
    return GameMemory::IsReadable(m_package, MW05::layout::FEPackageObjectTail + sizeof(void*));
}

const char* FEPackage::GetName() const
{
    return IsValid() ? MW05::GetField<const char*>(m_package, MW05::layout::FEPackageName) : nullptr;
}

FEObject FEPackage::FindObject(std::uint32_t hash) const
{
    using Find = native::FEObject*(NFSMOD_THISCALL*)(native::FEPackage*, std::uint32_t);
    const auto find = GameMemory::GetRebasedFunction<Find>(MW05::address::function::FEPackageFindObjectByHash);
    return FEObject(
        IsValid() && GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(find))
            ? find(m_package, hash)
            : nullptr
    );
}

bool FEPackage::CloneObjectAfter(
    FEObject source, std::uint32_t name) const
{
    if (!IsValid() || !source.IsValid())
    {
        return false;
    }
    const auto clone = source.Clone(false);
    if (!clone.IsValid())
    {
        return false;
    }
    clone.SetNameHash(name);
    clone.ClearCachedObject();
    void* original = source.GetNativeObject();
    void* object = clone.GetNativeObject();
    void* next = MW05::GetField<void*>(original, MW05::layout::FEObjectNext);
    MW05::GetField<void*>(object, MW05::layout::FEObjectPrevious) = original;
    MW05::GetField<void*>(object, MW05::layout::FEObjectNext) = next;
    MW05::GetField<void*>(original, MW05::layout::FEObjectNext) = object;
    if (GameMemory::IsReadable(next, MW05::layout::FEObjectPrevious + sizeof(void*)))
    {
        MW05::GetField<void*>(next, MW05::layout::FEObjectPrevious) = object;
    }
    if (MW05::GetField<void*>(m_package, MW05::layout::FEPackageObjectTail) == original)
    {
        MW05::GetField<void*>(m_package, MW05::layout::FEPackageObjectTail) = object;
    }
    ++MW05::GetField<std::uint32_t>(m_package, MW05::layout::FEPackageObjectCount);
    return FindObject(name).IsValid();
}

} // namespace NFSMODSDK::MW05
