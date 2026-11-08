#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
// Borrowed native interpolators/map. Entry points are validated by the menu
// installer; these views must not outlive the current screen callback.
class MapInterpolator final
{
public:
    explicit MapInterpolator(native::MapInterpolator* object) :
        m_object(object)
    {
    }

    void SetDestination(const float (&position)[2]) const;
    void SnapToDestination() const;

private:
    native::MapInterpolator* m_object;
};

class FrontendMap final
{
public:
    explicit FrontendMap(native::FrontendMap* object) :
        m_object(object)
    {
    }

    bool IsValid() const;
    void Setup(native::FrontendMapResource* resource) const;
    MapInterpolator GetZoom() const;
    MapInterpolator GetPosition() const;
    void Update() const;

private:
    native::FrontendMap* m_object;
};
} // namespace NFSMODSDK::MW05
