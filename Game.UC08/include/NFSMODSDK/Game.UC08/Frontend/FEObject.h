#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>
#include <cstdint>

namespace NFSMODSDK::UC08
{
// Partial native views. Only recovered fields/methods are exposed; these are
// not complete game object definitions. Controller/profile objects are game-owned;
// only the recovered 16-byte Attrib instances are constructed on our stack.
// Global class names are confirmed by the executable's RTTI.
class FEObject
{
public:
    void SetColor(std::uint32_t color);
};

class FEUserProfileInitStage
{
public:
    std::uintptr_t Initialize();
};

namespace FE
{
class FEMainMenu;
}
} // namespace NFSMODSDK::UC08
