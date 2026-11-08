#include <NFSMODSDK/Game.MW05/AI/AICatalog.h>
#include <NFSMODSDK/Game.MW05/Common.h>

#include <NFSMODSDK/Game.MW05/Vehicle/VehicleAbi.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>

namespace NFSMODSDK::MW05
{
namespace
{
template <typename Kind>
struct Entry
{
    Kind kind;
    const char* name;
};

// Catalog of native names found in this EXE. Membership does not establish
// that a goal can be assigned to every unit or that its factory is available.
constexpr Entry<AIGoal> Goals[] = {
    {AIGoal::None, "AIGoalNone"},
    {AIGoal::Patrol, "AIGoalPatrol"},
    {AIGoal::Pursuit, "AIGoalPursuit"},
    {AIGoal::Racer, "AIGoalRacer"},
    {AIGoal::Traffic, "AIGoalTraffic"},
    {AIGoal::FleePursuit, "AIGoalFleePursuit"},
    {AIGoal::PullOver, "AIGoalPullOver"},
    {AIGoal::StaticRoadBlock, "AIGoalStaticRoadBlock"},
    {AIGoal::Ram, "AIGoalRam"},
    {AIGoal::HeadOnRam, "AIGoalHeadOnRam"},
    {AIGoal::Pit, "AIGoalPit"},
    {AIGoal::StopShort, "AIGoalStopShort"},
    {AIGoal::HeliPursuit, "AIGoalHeliPursuit"},
    {AIGoal::HeliRoadBlock, "AIGoalHeliRoadBlock"},
    {AIGoal::HeliExit, "AIGoalHeliExit"},
};

constexpr Entry<AIAction> Actions[] = {
    {AIAction::None, "AIActionNone"},
    {AIAction::Traffic, "AIActionTraffic"},
    {AIAction::Race, "AIActionRace"},
    {AIAction::PursuitOffRoad, "AIActionPursuitOffRoad"},
    {AIAction::TooDamaged, "AIActionTooDamaged"},
    {AIAction::GetUnstuck, "AIActionGetUnstuck"},
    {AIAction::Airborne, "AIActionAirborne"},
    {AIAction::StopShort, "AIActionStopShort"},
    {AIAction::Ram, "AIActionRam"},
    {AIAction::HeadOnRam, "AIActionHeadOnRam"},
    {AIAction::StaticRoadBlock, "AIActionStaticRoadBlock"},
    {AIAction::Spline, "AIActionSpline"},
    {AIAction::Strafe, "AIActionStrafe"},
    {AIAction::JackKnife, "AIActionJackKnife"},
    {AIAction::HeliPursuit, "AIActionHeliPursuit"},
    {AIAction::HeliExit, "AIActionHeliExit"},
};

using HashFunction = std::uint32_t(NFSMOD_CDECL*)(const char*);

HashFunction GetHashFunction()
{
    return GameMemory::MatchesCode(MW05::address::function::BuildStringHash, MW05::abi::Vehicle::GoalHashSignature)
        ? GameMemory::GetRebasedFunction<HashFunction>(MW05::address::function::BuildStringHash)
        : nullptr;
}

template <typename Kind, std::size_t Size>
const char* NameOf(Kind kind, const Entry<Kind> (&entries)[Size])
{
    for (const auto& entry : entries)
    {
        if (entry.kind == kind)
        {
            return entry.name;
        }
    }
    return nullptr;
}

bool HashName(const char* name, std::uint32_t& hash)
{
    hash = 0;
    const auto function = GetHashFunction();
    if (!name || !function)
    {
        return false;
    }
    hash = function(name);
    return true;
}

template <typename Kind, std::size_t Size>
std::optional<Kind> Find(std::uint32_t hash, const Entry<Kind> (&entries)[Size])
{
    const auto function = GetHashFunction();
    if (function)
    {
        for (const auto& entry : entries)
        {
            if (function(entry.name) == hash)
            {
                return entry.kind;
            }
        }
    }
    return std::nullopt;
}
} // namespace

const char* GetName(AIGoal goal) { return NameOf(goal, Goals); }
const char* GetName(AIAction action) { return NameOf(action, Actions); }
bool GetHash(AIGoal goal, std::uint32_t& hash) { return HashName(GetName(goal), hash); }
bool GetHash(AIAction action, std::uint32_t& hash) { return HashName(GetName(action), hash); }
std::optional<AIGoal> FindGoal(std::uint32_t hash) { return Find(hash, Goals); }
std::optional<AIAction> FindAction(std::uint32_t hash) { return Find(hash, Actions); }
} // namespace NFSMODSDK::MW05
