#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
class FrontendScreen final
{
public:
    explicit FrontendScreen(native::FrontendScreen* object) :
        m_object(object)
    {
    }

    const char* GetPackageName() const;

private:
    native::FrontendScreen* m_object;
};
} // namespace NFSMODSDK::MW05
