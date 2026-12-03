#pragma once

#include <cstdint>

namespace NFSMODSDK::UC08::FE
{
class FEControllerOptionsScreenPC
{
public:
    static FEControllerOptionsScreenPC* GetInstance();
    unsigned GetDeviceType() const;
    void BackupBindings();
    bool HasAcceptedChanges() const;
    std::uintptr_t Destroy(unsigned flags);
};
} // namespace NFSMODSDK::UC08::FE
