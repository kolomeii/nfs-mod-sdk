#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Career/PlayerCarDatabase.h>

#include <cstdint>

namespace NFSMODSDK::MW05
{
// Borrowed profile identity, not an owning C++ UserProfile declaration.
class UserProfile final
{
public:
    explicit UserProfile(native::UserProfile* profile) :
        m_profile(profile)
    {
    }

    native::UserProfile* GetNativeObject() const
    {
        return m_profile;
    }

    bool ReadCurrentCar(std::uint32_t& key) const;
    bool SetCurrentCar(std::uint32_t key) const;
    bool ReadCurrentBin(unsigned& bin) const;
    PlayerCarDatabase GetCars() const;

private:
    native::UserProfile* m_profile = nullptr;
};

// Resolve on each frontend operation. Mode checks do not validate the entire
// embedded car database; callers that mutate it still use CareerCarContext.
class FrontendDatabase final
{
public:
    static FrontendDatabase Get();
    static FrontendDatabase CreateFromNative(native::FrontendDatabase* database);
    bool SelectCurrentCar(UserProfile profile, std::uint32_t key) const;
    UserProfile GetUserProfile() const;
    bool HasMenuMode(std::uint32_t mask) const;
    bool IsOfflineQuickRace() const;
    bool ReadMenuMode(std::uint32_t& mode) const;
    bool SetMenuMode(std::uint32_t mode) const;

private:
    native::FrontendDatabase* m_database = nullptr;
};
} // namespace NFSMODSDK::MW05
