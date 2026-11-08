#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Frontend/FEObject.h>

namespace NFSMODSDK::MW05
{
// Native package identity, borrowed only for a live frontend callback.
class FEPackage final
{
public:
    explicit FEPackage(native::FEPackage* package = nullptr) :
        m_package(package)
    {
    }

    native::FEPackage* GetNativeObject() const
    {
        return m_package;
    }

    bool IsValid() const;
    const char* GetName() const;
    FEObject FindObject(std::uint32_t hash) const;
    bool CloneObjectAfter(FEObject source, std::uint32_t name) const;

private:
    native::FEPackage* m_package;
};
} // namespace NFSMODSDK::MW05
