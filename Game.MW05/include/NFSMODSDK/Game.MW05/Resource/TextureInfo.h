#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class TextureInfo final
{
public:
    static TextureInfo FindLoaded(std::uint32_t hash);
    bool Matches(std::uint32_t hash) const;

private:
    explicit TextureInfo(native::TextureInfo* object) :
        m_object(object)
    {
    }

    native::TextureInfo* m_object;
};
} // namespace NFSMODSDK::MW05
