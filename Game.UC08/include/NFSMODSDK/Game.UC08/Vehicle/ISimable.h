#pragma once

namespace NFSMODSDK::UC08
{
class IVehicle;

// Borrowed game-owned interface; resolve again after a callback or world change.
class ISimable
{
public:
    unsigned GetOwnerHandle() const;
    IVehicle* GetVehicle();
};
}
