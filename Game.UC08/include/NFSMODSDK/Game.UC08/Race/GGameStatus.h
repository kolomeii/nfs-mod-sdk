#pragma once

namespace NFSMODSDK::UC08
{
// Borrowed game status; query on the game thread. Do not retain across a world change.
class GGameStatus final
{
public:
    static GGameStatus* GetInstance();
    // Includes the native mission-script loading barrier.
    bool IsLoading() const;
private:
    GGameStatus() = delete;
    ~GGameStatus() = delete;
};
}
