#include <NFSMODSDK/Game.MW05/Frontend/FrontendDatabase.h>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Career/CarRecordAbi.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
bool UserProfile::ReadCurrentCar(std::uint32_t& key) const
{
    if (!GameMemory::IsReadable(m_profile, MW05::layout::UserProfileCurrentCar + sizeof(std::uint32_t)))
    {
        return false;
    }
    key = MW05::GetField<std::uint32_t>(m_profile, MW05::layout::UserProfileCurrentCar);
    return true;
}

bool UserProfile::SetCurrentCar(std::uint32_t key) const
{
    if (key == MW05::car_record::InvalidKey || !GameMemory::IsReadable(
            m_profile,
            MW05::layout::UserProfileCurrentCar + sizeof(std::uint32_t)
        ))
    {
        return false;
    }
    MW05::GetField<std::uint32_t>(m_profile, MW05::layout::UserProfileCurrentCar) = key;
    return true;
}

bool UserProfile::ReadCurrentBin(unsigned& bin) const
{
    if (!GameMemory::IsReadable(m_profile, MW05::layout::UserProfileCurrentBin + 1u) || !MW05::GetField<std::uint8_t>(
            m_profile,
            0u
        ))
    {
        return false;
    }
    bin = MW05::GetField<std::uint8_t>(m_profile, MW05::layout::UserProfileCurrentBin);
    return true;
}

PlayerCarDatabase UserProfile::GetCars() const
{
    const bool readable = GameMemory::IsReadable(
        m_profile,
        MW05::layout::UserProfilePlayerCarDatabase + MW05::layout::FEPlayerCarDatabaseSize
    );
    return PlayerCarDatabase(
        readable
            ? reinterpret_cast<native::PlayerCarDatabase*>(
                reinterpret_cast<std::uint8_t*>(m_profile) + MW05::layout::UserProfilePlayerCarDatabase)
            : nullptr
    );
}

FrontendDatabase FrontendDatabase::Get()
{
    FrontendDatabase result;
    auto** slot = reinterpret_cast<native::FrontendDatabase**>(GameMemory::Rebase(
        MW05::address::global::FrontendDatabase
    ));
    if (GameMemory::IsReadable(slot) && GameMemory::IsReadable(*slot, MW05::layout::FrontendDatabaseModeExtent))
    {
        result.m_database = *slot;
    }
    return result;
}

FrontendDatabase FrontendDatabase::CreateFromNative(native::FrontendDatabase* database)
{
    FrontendDatabase result;
    if (GameMemory::IsReadable(database, MW05::layout::FrontendDatabaseModeExtent))
    {
        result.m_database = database;
    }
    return result;
}

bool FrontendDatabase::SelectCurrentCar(UserProfile profile, std::uint32_t carKey) const
{
    if (carKey == MW05::car_record::InvalidKey || !GameMemory::IsReadable(
            m_database,
            MW05::layout::FrontendDatabaseMinimumReadableSize
        ) || !GameMemory::IsReadable(
            profile.GetNativeObject(),
            MW05::layout::UserProfileCurrentCar + sizeof(std::uint32_t)
        ))
    {
        return false;
    }

    const std::uint32_t activePlayer = MW05::GetField<const std::uint32_t>(
        m_database,
        MW05::layout::FrontendDatabaseActivePlayer
    );
    if (activePlayer >= MW05::layout::FrontendDatabasePlayerCount)
    {
        return false;
    }
    const std::size_t activeCarOffset = MW05::layout::FrontendDatabasePlayerState + activePlayer *
                                        MW05::layout::FrontendDatabasePlayerStateStride +
                                        MW05::layout::FrontendDatabasePlayerStateCurrentCar;
    if (!GameMemory::IsReadable(m_database, activeCarOffset + sizeof(std::uint32_t)))
    {
        return false;
    }

    // Match the two writes made by the stock selector at speed.exe 0x57F620
    // and 0x57F632. The second location is the source used by frontend car
    // construction while no career race context is active.
    if (!profile.SetCurrentCar(carKey))
    {
        return false;
    }
    MW05::GetField<std::uint32_t>(m_database, activeCarOffset) = carKey;
    return true;
}

UserProfile FrontendDatabase::GetUserProfile() const
{
    return UserProfile(
        m_database ? MW05::GetField<native::UserProfile*>(m_database, MW05::layout::FrontendDatabaseUserProfile) : nullptr
    );
}

bool FrontendDatabase::HasMenuMode(std::uint32_t mask) const
{
    return m_database && (MW05::GetField<std::uint32_t>(m_database, MW05::layout::FrontendDatabaseMainMenuMode) & mask) ==
           mask;
}

bool FrontendDatabase::IsOfflineQuickRace() const
{
    // UIQRTrackOptions checks bits 3/6 for online/LAN (7BA7D0..7BA7E4).
    // UIMain's quick-race option sets bit 2 at 51AD2F; return from a quick
    // race restores it at 624232. High navigation bits do not change the role.
    return m_database && (MW05::GetField<std::uint32_t>(m_database, MW05::layout::FrontendDatabaseMainMenuMode) & 0x7Fu) ==
           0x04u;
}

bool FrontendDatabase::ReadMenuMode(std::uint32_t& mode) const
{
    if (!m_database)
    {
        return false;
    }
    mode = MW05::GetField<std::uint32_t>(m_database, MW05::layout::FrontendDatabaseMainMenuMode);
    return true;
}

bool FrontendDatabase::SetMenuMode(std::uint32_t mode) const
{
    if (!m_database)
    {
        return false;
    }
    MW05::GetField<std::uint32_t>(m_database, MW05::layout::FrontendDatabaseMainMenuMode) = mode;
    return true;
}
} // namespace NFSMODSDK::MW05
