#pragma once

#include <NFSMODSDK/Game.MW05/Forward.h>
#include <NFSMODSDK/Core/CallingConventions.h>
#include <cstddef>

namespace NFSMODSDK::MW05
{
// Only the established three pointer fields; pointee ownership remains native.
struct FEngScreenConstructorData final
{
    const char* packageName;
    native::FrontendOwner* frontendOwner;
    native::FrontendScreenContext* context;
};

using FEngScreenFactory = native::FrontendScreen*(NFSMOD_CDECL*)(FEngScreenConstructorData*);

struct FEngScreenFactoryRecord final
{
    const char* szPackageName = nullptr;
    FEngScreenFactory pFactory = nullptr;
};

static_assert(sizeof(FEngScreenFactoryRecord) == 8u);
static_assert(offsetof(FEngScreenFactoryRecord, szPackageName) == 0u);
static_assert(offsetof(FEngScreenFactoryRecord, pFactory) == 4u);

} // namespace NFSMODSDK::MW05
