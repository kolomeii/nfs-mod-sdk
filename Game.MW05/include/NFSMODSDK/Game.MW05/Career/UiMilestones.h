#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Frontend/GridMenu.h>
#include <NFSMODSDK/Game.MW05/Frontend/FrontendMap.h>

namespace NFSMODSDK::MW05
{
// Borrowed screen; only use during a validated live menu callback.
class UIMilestones final
{
public:
    explicit UIMilestones(native::UIMilestones* object) :
        m_object(object)
    {
    }

    static UIMilestones CreateFromGrid(native::GridMenu* grid);

    native::UIMilestones* GetNativeObject() const
    {
        return m_object;
    }

    const char* GetPackageName() const;
    GridMenu GetGrid() const;
    FrontendMap GetMap() const;
    native::FrontendMapResource* GetMapResource() const;
    unsigned GetSelectedIndex(unsigned count) const;
    void SetTitleObject(std::uint32_t hash) const;
    void NotifyGrid(std::uint32_t message, void* object, std::uint32_t param1, std::uint32_t param2) const;

private:
    native::UIMilestones* m_object;
};
} // namespace NFSMODSDK::MW05
