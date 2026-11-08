#include <NFSMODSDK/Game.MW05/Frontend/FEngScreenFactoryTable.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>

#include <windows.h>

namespace NFSMODSDK::MW05
{
bool FEngScreenFactoryTable::IsValid() const
{
    const auto begin = GameMemory::Rebase(MW05::address::global::FEngScreenFactoryTableBegin);
    const auto end = GameMemory::Rebase(MW05::address::global::FEngScreenFactoryTableEnd);
    return GameMemory::IsReadable(reinterpret_cast<const void*>(begin), end - begin);
}

MW05::FEngScreenFactoryRecord* FEngScreenFactoryTable::FindRecord(const char* packageName) const
{
    if (!packageName || !IsValid())
    {
        return nullptr;
    }
    const auto begin = GameMemory::Rebase(MW05::address::global::FEngScreenFactoryTableBegin);
    const auto end = GameMemory::Rebase(MW05::address::global::FEngScreenFactoryTableEnd);
    for (auto address = begin; address < end; address += sizeof(MW05::FEngScreenFactoryRecord))
    {
        auto* record = reinterpret_cast<MW05::FEngScreenFactoryRecord*>(address);
        if (GameMemory::IsReadable(record->szPackageName, 1u)
            && lstrcmpiA(record->szPackageName, packageName) == 0)
        {
            return record;
        }
    }
    return nullptr;
}
} // namespace NFSMODSDK::MW05
