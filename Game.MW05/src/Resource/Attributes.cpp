#include <NFSMODSDK/Game.MW05/Resource/Attributes.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>
#include <NFSMODSDK/Game.MW05/ExecutableProfile.h>
#include <NFSMODSDK/Game.MW05/Vehicle/CarModelAttributesAbi.h>

namespace NFSMODSDK::MW05
{
using Profile = MW05::abi::CarModelAttributes;

AttributeCollection AttributeCollection::Find(std::uint32_t type, std::uint32_t key)
{
    if (!GameMemory::MatchesCode(MW05::address::function::AttribFindCollection, Profile::FindCollectionSignature))
    {
        return AttributeCollection{};
    }
    using FindCollection = native::AttributeCollection*(NFSMOD_CDECL*)(std::uint32_t, std::uint32_t);
    return AttributeCollection(
        reinterpret_cast<native::AttributeCollection*>(GameMemory::GetRebasedFunction<FindCollection>(
            MW05::address::function::AttribFindCollection
        )(type, key))
    );
}

bool AttributeCollection::IsValid() const
{
    return GameMemory::IsReadable(m_object, MW05::layout::AttributeCollectionSize);
}

std::uint32_t AttributeCollection::GetKey() const
{
    return IsValid() ? MW05::GetField<std::uint32_t>(m_object, MW05::layout::AttributeCollectionKey) : 0u;
}

AttributeCollection AttributeInstance::GetCollection() const
{
    return AttributeCollection(
        reinterpret_cast<native::AttributeCollection*>(GameMemory::IsReadable(
                                                           m_object,
                                                           MW05::layout::AttributeInstanceCollectionExtent
                                                       )
                                                           ? MW05::GetField<native::AttributeCollection*>(
                                                               m_object,
                                                               MW05::layout::AttributeInstanceCollection
                                                           )
                                                           : nullptr)
    );
}

bool AttributeInstance::AssignCollection(AttributeCollection collection) const
{
    if (!GameMemory::IsReadable(m_object, MW05::layout::AttributeInstanceCollectionExtent) || !collection.IsValid() || !
        GameMemory::MatchesCode(
            MW05::address::function::AttribAssignCollection,
            MW05::profile::kExpectedAttribAssignCollection
        ))
    {
        return false;
    }
    using Assign = void(NFSMOD_THISCALL*)(native::AttributeInstance*, native::AttributeCollection*);
    GameMemory::GetRebasedFunction<Assign>(MW05::address::function::AttribAssignCollection)(
        m_object,
        collection.GetNativeObject()
    );
    return true;
}

const std::uint32_t* AttributeInstance::Get(std::uint32_t key, unsigned index) const
{
    if (!GetCollection().IsValid() || !GameMemory::MatchesCode(
            MW05::address::function::AttributeGet,
            Profile::GetAttributeSignature
        ))
    {
        return nullptr;
    }
    using GetAttribute = const std::uint32_t*(NFSMOD_THISCALL*)(native::AttributeInstance*, std::uint32_t, unsigned);
    return GameMemory::GetRebasedFunction<GetAttribute>(MW05::address::function::AttributeGet)(m_object, key, index);
}
} // namespace NFSMODSDK::MW05
