#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
// Partial borrowed native music context. Identity is opaque and must be
// resolved through AudioManager again before accessing a retained context.
class MusicContext final
{
public:
    explicit MusicContext(native::MusicContext* object = nullptr) :
        m_object(object)
    {
    }

    native::MusicContext* GetIdentity() const
    {
        return m_object;
    }

    bool ReadPursuitReferences(int& count) const;
    bool SetPursuitReferences(int count) const;

private:
    native::MusicContext* m_object;
};
} // namespace NFSMODSDK::MW05
