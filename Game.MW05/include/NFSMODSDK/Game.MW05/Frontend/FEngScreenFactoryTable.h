#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

#include <NFSMODSDK/Game.MW05/Frontend/FEngScreenFactory.h>

namespace NFSMODSDK::MW05
{
// Borrowed stock table. Returned records remain owned by the game; writing a
// factory still requires the caller's existing memory-protection protocol.
class FEngScreenFactoryTable final
{
public:
    bool IsValid() const;
    MW05::FEngScreenFactoryRecord* FindRecord(const char* packageName) const;
};
} // namespace NFSMODSDK::MW05
