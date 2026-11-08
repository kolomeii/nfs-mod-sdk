#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/Frontend/FEScreens.h>

namespace NFSMODSDK::UC08
{
namespace EA::Memcard
{
// Partial view; RTTI identifies MemcardSaveGame. The game owns its buffers.
class MemcardSaveGame
{
public:
    void Load();
    void ResetData();
    bool CanResetData() const;
    bool ShouldLoad() const;
    bool IsLoadSuccessful() const;
    const void* GetData() const;
};
} // namespace EA::Memcard
} // namespace NFSMODSDK::UC08
