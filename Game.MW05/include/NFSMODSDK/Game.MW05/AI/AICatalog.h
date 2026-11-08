#pragma once

#include <NFSMODSDK/Game.MW05/AI/AIAction.h>
#include <NFSMODSDK/Game.MW05/AI/AIGoal.h>

#include <cstdint>
#include <optional>

namespace NFSMODSDK::MW05
{
const char* GetName(AIGoal goal);
const char* GetName(AIAction action);
bool GetHash(AIGoal goal, std::uint32_t& hash);
bool GetHash(AIAction action, std::uint32_t& hash);
std::optional<AIGoal> FindGoal(std::uint32_t hash);
std::optional<AIAction> FindAction(std::uint32_t hash);
} // namespace NFSMODSDK::MW05
