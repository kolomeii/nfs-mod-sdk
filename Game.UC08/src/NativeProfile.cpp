#include <NFSMODSDK/Game.UC08/Types/NativeClasses.h>

#include <NFSMODSDK/Core/Diagnostics.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>

namespace NFSMODSDK::UC08
{

namespace
{
bool IsDatabaseReady()
{
    const auto* database = ReadPreferred<void*>(address::DatabaseSingleton);
    return database && ReadMemory<void*>(Field<void*>(database, layout::DatabaseConnection)) &&
           MatchesBytes(address::ReadDatabaseInt, address::ReadDatabaseIntPrefix) &&
           MatchesBytes(address::WriteDatabaseInt, address::WriteDatabaseIntPrefix);
}
} // namespace

unsigned Database::UserProfile::GetActiveCar()
{
    return IsDatabaseReady() ? functions::ReadDatabaseInt(profile::UserDataTable, profile::KeyColumn,
                                                         profile::ValueColumn, profile::ActiveCarKey)
                             : CarRecord::InvalidHandle;
}

unsigned Database::UserProfile::RepairActiveCar(unsigned preferredHandle)
{
    if (!IsDatabaseReady())
    {
        return CarRecord::InvalidHandle;
    }
    const auto active = GetActiveCar();
    auto* cars = GetCarDB();
    // The caller vouches for the preferred car's role; the fallback stays a career car.
    const auto* selected = cars->FindRecord(preferredHandle);
    if (!selected || !selected->IsUsable())
    {
        selected = cars->FindRecord(active);
        if (selected && !selected->IsDriveable())
        {
            selected = nullptr;
        }
    }
    if (!selected)
    {
        const auto* records = cars->GetRecords();
        for (unsigned i = 0; records && i < FEPlayerCarDB::Capacity; ++i)
        {
            if (records[i].IsDriveable())
            {
                selected = records + i;
                break;
            }
        }
    }
    if (selected)
    {
        const auto replacement = selected->handle;
        if (replacement == active)
        {
            return active;
        }
        functions::WriteDatabaseInt(profile::UserDataTable, profile::KeyColumn, profile::ValueColumn,
                                     profile::ActiveCarKey, replacement);
        if (functions::ReadDatabaseInt(profile::UserDataTable, profile::KeyColumn, profile::ValueColumn,
                                       profile::ActiveCarKey) == replacement)
        {
            NFSMODSDK::LogMessage(NFSMODSDK::LogLevel::Always, "Career active car restored: %08X -> %08X.", active, replacement);
            return replacement;
        }
    }
    NFSMODSDK::LogMessage(NFSMODSDK::LogLevel::Error, "Cannot repair career active car %08X: no usable replacement or database update failed.", active);
    return CarRecord::InvalidHandle;
}

void EA::Memcard::MemcardSaveGame::Load()
{
    functions::LoadMemcard(this);
}

void EA::Memcard::MemcardSaveGame::ResetData()
{
    functions::ResetMemcard(this);
}

bool EA::Memcard::MemcardSaveGame::CanResetData() const
{
    const auto* manager = ReadPreferred<void*>(address::MemcardManagerSingleton);
    return manager && !ReadMemory<bool>(Field<bool>(manager, layout::MemcardSuppressDefaults), true);
}

const void* EA::Memcard::MemcardSaveGame::GetData() const
{
    return ReadMemory<const void*>(Field<const void*>(this, layout::MemcardData));
}

bool EA::Memcard::MemcardSaveGame::ShouldLoad() const
{
    return GetData() && !ReadMemory<bool>(Field<bool>(this, layout::MemcardSkipLoad), true);
}

bool EA::Memcard::MemcardSaveGame::IsLoadSuccessful() const
{
    return ReadMemory<bool>(Field<bool>(this, layout::MemcardLoadComplete)) &&
           !ReadPreferred<bool>(address::MemcardLoadFailed);
}
} // namespace NFSMODSDK::UC08
