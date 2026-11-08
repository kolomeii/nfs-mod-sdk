#pragma once

#include <NFSMODSDK/Game.UC08/ExecutableProfile.h>

#include <array>
#include <cstring>
#include <type_traits>

namespace NFSMODSDK::UC08
{
// Only for storage owned by this operation or borrowed from a live native
// callback/registry. The caller must re-resolve after a destructive callback;
// neither this helper nor an OS page query establishes object lifetime.
template <class T>
T ReadLiveMemory(const void* source, T fallback = {})
{
    static_assert(std::is_trivially_copyable_v<T>, "Native reads require a trivially copyable value");
    if (!source)
    {
        return fallback;
    }
    T value{};
    std::memcpy(&value, source, sizeof(value));
    return value;
}

// Profile globals/constants in the main module, after integration validation.
// Read the current value every time; do not cache the object stored in a global.
template <class T>
T ReadLivePreferred(std::uintptr_t address)
{
    return ReadLiveMemory<T>(reinterpret_cast<const void*>(Rebase(address)));
}

template <class Signature>
Signature GetLiveVirtualMethod(const void* object, std::size_t slot)
{
    const auto* table = ReadLiveMemory<const unsigned char*>(object);
    return reinterpret_cast<Signature>(table ? ReadLiveMemory<std::uintptr_t>(table + slot) : 0);
}

template <class T>
T ReadMemory(const void* source, T fallback = {})
{
    static_assert(std::is_trivially_copyable_v<T>, "Native reads require a trivially copyable value");
    if (!IsReadable(source, sizeof(T)))
    {
        return fallback;
    }
    T value{};
    std::memcpy(&value, source, sizeof(value));
    return value;
}

template <class T>
T ReadPreferred(std::uintptr_t address)
{
    return ReadMemory<T>(reinterpret_cast<const void*>(Rebase(address)));
}

template <class Signature>
Signature GetVirtualMethod(const void* object, std::size_t slot)
{
    const auto* table = ReadMemory<const unsigned char*>(object);
    return reinterpret_cast<Signature>(table ? ReadMemory<std::uintptr_t>(table + slot) : 0);
}

template <class T>
T* Field(void* object, std::size_t offset)
{
    return reinterpret_cast<T*>(static_cast<unsigned char*>(object) + offset);
}

template <class T>
const T* Field(const void* object, std::size_t offset)
{
    return reinterpret_cast<const T*>(static_cast<const unsigned char*>(object) + offset);
}

template <std::size_t Size>
bool MatchesBytes(std::uintptr_t preferredAddress, const std::array<unsigned char, Size>& bytes)
{
    const auto* memory = reinterpret_cast<const void*>(Rebase(preferredAddress));
    return IsReadable(memory, Size) && std::memcmp(memory, bytes.data(), Size) == 0;
}
} // namespace NFSMODSDK::UC08
