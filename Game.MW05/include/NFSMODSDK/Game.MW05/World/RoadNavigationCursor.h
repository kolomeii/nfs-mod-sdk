#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
// Borrowed cursor owned by a vehicle. Unlike RoadNavigation, never constructs
// or destroys native state and cannot survive a world transition.
class RoadNavigationCursor final
{
public:
    explicit RoadNavigationCursor(native::RoadNavigation* object = nullptr) :
        m_object(object)
    {
    }

    bool ReadStreetSpeechId(int& street) const;

private:
    native::RoadNavigation* m_object;
};
} // namespace NFSMODSDK::MW05
