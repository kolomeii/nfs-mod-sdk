#pragma once

#include <NFSMODSDK/Core/Vector3.h>

namespace NFSMODSDK::UC08
{
bool IsLocalPlayerPlacementReady();
// Streams the destination and calls the game's native placement route. Game
// thread only; after the call do not use objects borrowed before it.
bool TryPlaceLocalPlayer(const Vector3& position, const Vector3& forward, float speed, unsigned localPlayer);
}
