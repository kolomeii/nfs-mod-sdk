#pragma once

#include <NFSMODSDK/Game.MW05/Types.h>
#include <NFSMODSDK/Core/CallingConventions.h>
#include <cstddef>

namespace NFSMODSDK::MW05
{
// Only the established three pointer fields; pointee ownership remains native.
struct FEngScreenConstructorData final
{
    const char* packageName;
    MW05::FrontendOwner* frontendOwner;
    MW05::FrontendScreenContext* context;
};

using FEngScreenFactory = MW05::FrontendScreen*(NFSMOD_CDECL*)(FEngScreenConstructorData*);

struct FEngScreenFactoryRecord final
{
    const char* szPackageName = nullptr;
    FEngScreenFactory pFactory = nullptr;
};

static_assert(sizeof(FEngScreenFactoryRecord) == 8u);
static_assert(offsetof(FEngScreenFactoryRecord, szPackageName) == 0u);
static_assert(offsetof(FEngScreenFactoryRecord, pFactory) == 4u);

} // namespace NFSMODSDK::MW05
