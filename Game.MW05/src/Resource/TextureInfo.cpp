#include <NFSMODSDK/Game.MW05/Resource/TextureInfo.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
TextureInfo TextureInfo::FindLoaded(std::uint32_t hash)
{
    using Find = native::TextureInfo*(NFSMOD_CDECL*)(std::uint32_t, int, int);
    const auto call = GameMemory::GetRebasedFunction<Find>(MW05::address::function::GetTextureInfo);
    return TextureInfo(
        GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(call)) ? call(hash, 0, 0) : nullptr
    );
}

bool TextureInfo::Matches(std::uint32_t hash) const
{
    return GameMemory::IsReadable(m_object, MW05::layout::TextureInfoSize) && MW05::GetField<std::uint32_t>(
               m_object,
               MW05::layout::TextureInfoNameHash
           ) == hash;
}
} // namespace NFSMODSDK::MW05
