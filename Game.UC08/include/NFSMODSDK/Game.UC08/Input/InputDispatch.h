#pragma once

#include <NFSMODSDK/Game.UC08/Input/InputAbi.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>

#if __has_include(<NFSMODSDK/Game.UC08/exe_versions/steam_1001/Input/HookSites.h>)
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Input/HookSites.h>
#include <NFSMODSDK/Game.UC08/exe_versions/steam_1001/Runtime.h>
#define NFSMODSDK_HAS_UC08_STEAM_INPUT 1
#endif

namespace NFSMODSDK::UC08::input
{
inline bool IsSteamInputHost()
{
#ifdef NFSMODSDK_HAS_UC08_STEAM_INPUT
    namespace steam = exe_versions::steam_1001;
    static const bool result = steam::IdentifyHost() == steam::Host::Steam1001;
    return result;
#else
    return false;
#endif
}

inline std::uintptr_t SelectInputAddress(std::uintptr_t securom, std::uintptr_t steam)
{
    return IsSteamInputHost() ? steam : securom;
}

template <class Signature>
class InputFunction final
{
public:
    constexpr InputFunction(std::uintptr_t securom, std::uintptr_t steam)
        : m_securom(securom), m_steam(steam)
    {
    }

    template <class... Args>
    decltype(auto) operator()(Args&&... args) const
    {
        return NativeFunction<Signature>{SelectInputAddress(m_securom, m_steam)}(std::forward<Args>(args)...);
    }

private:
    std::uintptr_t m_securom;
    std::uintptr_t m_steam;
};
}
