#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Frontend/FEPackage.h>

namespace NFSMODSDK::MW05
{
class FEngManager final
{
public:
    static FEngManager Get();

    native::FEngManager* GetNativeObject() const
    {
        return m_manager;
    }

    FEPackage FindPackage(const char* name) const;

private:
    explicit FEngManager(native::FEngManager* manager) :
        m_manager(manager)
    {
    }

    native::FEngManager* m_manager;
};
} // namespace NFSMODSDK::MW05
