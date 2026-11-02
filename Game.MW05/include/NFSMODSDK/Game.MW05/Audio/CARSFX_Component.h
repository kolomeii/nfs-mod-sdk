#pragma once

#include <NFSMODSDK/Game.MW05/Audio/NativeAudioObjects.h>
#include <NFSMODSDK/Game.MW05/Forward.h>

#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Native CARSFX objects are borrowed from the game; never allocate these
// partial declarations with C++ new or destroy them with delete.
class CARSFX_Component
{
public:

    void*& GetNext()
    {
        return GetNative()->mNext;
    }

    void* GetNext() const
    {
        return GetNative()->mNext;
    }

    std::uint32_t& GetKey()
    {
        return GetNative()->mKey;
    }

    std::uint32_t GetKey() const
    {
        return GetNative()->mKey;
    }

private:
    native::CARSFX_Component* GetNative()
    {
        return reinterpret_cast<native::CARSFX_Component*>(this);
    }

    const native::CARSFX_Component* GetNative() const
    {
        return reinterpret_cast<const native::CARSFX_Component*>(this);
    }
};
} // namespace NFSMODSDK::MW05
