#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Core/Vector3.h>
#include <NFSMODSDK/Game.MW05/Layouts.h>
#include <NFSMODSDK/Game.MW05/World/RoadNavigationAbi.h>
#include <cstdint>

namespace NFSMODSDK::MW05
{
// Owns one native navigation cursor. Its internal links cannot be copied.
class RoadNavigation final
{
public:
    static bool IsAvailable();
    // Requires IsAvailable(); construct and destroy within one world callback.
    RoadNavigation();
    ~RoadNavigation();
    RoadNavigation(const RoadNavigation&) = delete;
    RoadNavigation& operator=(const RoadNavigation&) = delete;
    bool Initialize(const Vector3& position, const Vector3& heading);
    void Advance(float distance, const Vector3& heading);
    bool IsValid() const;
    Vector3 GetPosition() const;
    Vector3 GetHeading() const;

private:
    alignas(MW05::layout::NativeVectorAlignment) std::uint8_t m_storage[MW05::abi::RoadNavigation::Size]{};
};
} // namespace NFSMODSDK::MW05
