#pragma once

namespace NFSMODSDK::UC08
{
class IVehicle;
class ISimable;

// Borrowed game-owned interface; resolve again after a callback or world change.
class IPlayer
{
public:
    static IPlayer* GetLocal(int port = 0);
    static IPlayer* FromListable(void* listable);
    ISimable* GetSimable();
    IVehicle* GetVehicle();
};
}
