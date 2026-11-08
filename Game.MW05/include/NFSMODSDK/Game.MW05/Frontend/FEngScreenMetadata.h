#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Frontend/FEngScreenFactory.h>

namespace NFSMODSDK::MW05
{
class FEngScreenMetadata final
{
public:
    explicit FEngScreenMetadata(native::FEngScreenMetadata* object) :
        m_object(object)
    {
    }

    bool IsValid() const;
    MW05::FEngScreenFactoryRecord* GetFactory() const;
    void SetFactory(MW05::FEngScreenFactoryRecord* factory) const;
    native::FrontendScreen* GetScreen() const;
    void SetScreen(native::FrontendScreen* screen) const;

private:
    native::FEngScreenMetadata* m_object;
};

class FEngResourceChunk final
{
public:
    explicit FEngResourceChunk(const native::FEngResourceChunk* object) :
        m_object(object)
    {
    }

    const char* GetPackageName() const;

private:
    const native::FEngResourceChunk* m_object;
};
} // namespace NFSMODSDK::MW05
