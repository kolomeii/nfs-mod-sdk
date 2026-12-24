#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>
#include <NFSMODSDK/Game.UC08/NativeClasses.h>

#include <NFSMODSDK/Core/Diagnostics.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>

namespace NFSMODSDK::UC08
{

namespace
{
bool IsDatabaseReady()
{
    const auto& contract = GetExecutableBindings();
    const auto* database = ReadPreferred<void*>(contract.databaseSingleton);
    return database && ReadMemory<void*>(Field<void*>(database, layout::DatabaseConnection)) &&
           VerifyProfileDatabase(contract);
}
} // namespace

unsigned Database::UserProfile::GetActiveCar()
{
    if (!IsDatabaseReady()) return CarRecord::InvalidHandle;
    const auto read = BoundFunction(functions::ReadDatabaseInt, GetExecutableBindings().readInt);
    return read(profile::UserDataTable, profile::KeyColumn, profile::ValueColumn, profile::ActiveCarKey);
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
        const auto write = BoundFunction(functions::WriteDatabaseInt, GetExecutableBindings().writeInt);
        write(profile::UserDataTable, profile::KeyColumn, profile::ValueColumn, profile::ActiveCarKey, replacement);
        if (GetActiveCar() == replacement)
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
    BoundFunction(functions::LoadMemcard, GetExecutableBindings().memcardLoad)(this);
}

void EA::Memcard::MemcardSaveGame::ResetData()
{
    BoundFunction(functions::ResetMemcard, GetExecutableBindings().memcardDefaults)(this);
}

bool EA::Memcard::MemcardSaveGame::CanResetData() const
{
    const auto* manager = ReadPreferred<void*>(GetExecutableBindings().memcardManager);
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
    if (!ReadMemory<bool>(Field<bool>(this, layout::MemcardLoadComplete))) return false;
    const auto& contract = GetExecutableBindings();
    if (contract.hasLoadError)
    {
        if (!VerifyProfileLoadStatus(contract)) return false;
        return !NativeFunction<unsigned(__cdecl*)()>{contract.hasLoadError}();
    }
    return !ReadPreferred<bool>(contract.loadFailureFlag);
}
} // namespace NFSMODSDK::UC08
