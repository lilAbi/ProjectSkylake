#ifndef PROJECTSKYLAKE_RULES_H
#define PROJECTSKYLAKE_RULES_H

#include "battle_results.h"
#include "commands.h"
#include "events.h"
#include "game/content/definitions.h"
#include "game/core/ids.h"
#include "game/core/results.h"
#include "game/core/types.h"

#include <span>
#include <vector>

class ContentCatalog;
class IRandomStream;
struct AbilityDefinition;
struct BattleState;

// Declares validation of battle commands against the current state and catalog.
class BattleRules {
public:
    // Checks whether the battle command is legal in the supplied state.
    Result<void> validate(const BattleState&, const BattleCommand&, const ContentCatalog&) const;
};

// Declares path and reachability queries for battlefield movement.
class MovementRules {
public:
    // Finds a movement path for the combatant to the requested position.
    Result<std::vector<GridPosition>> path(const BattleState&, CombatantID, GridPosition) const;
    // Finds positions the combatant can reach from its current tile.
    Result<std::vector<GridPosition>> reachable(const BattleState&, CombatantID) const;
};

// Declares how proposed targets are resolved against ability targeting rules.
class TargetingRules {
public:
    // Checks and resolves the proposed target for the ability and acting combatant.
    Result<AbilityTarget> resolve(const BattleState&, CombatantID, const AbilityDefinition&, const AbilityTarget&) const;
};

// Declares how ability effects update a candidate battle state.
class EffectResolver {
public:
    // Applies effects to the candidate state and returns the resulting events.
    Result<std::vector<BattleEvent>> apply(BattleState& candidate, CombatantID source, const AbilityTarget&, std::span<const EffectDefinition>, const ContentCatalog&, IRandomStream&) const;
};

// Declares status-effect processing at combatant turn boundaries.
class StatusSystem {
public:
    // Processes start-of-turn statuses and collects their effects as events.
    Result<std::vector<BattleEvent>> begin_turn(BattleState& candidate, CombatantID, const ContentCatalog&, IRandomStream&) const;
    // Processes end-of-turn statuses and collects the resulting events.
    Result<std::vector<BattleEvent>> end_turn(BattleState& candidate, CombatantID, const ContentCatalog&) const;
};

// Declares the battle outcome check for the current objective.
class ObjectiveEvaluator {
public:
    // Returns an outcome once the battle state satisfies an ending condition.
    std::optional<Battle_outcome> evaluate(const BattleState&, const ContentCatalog&) const;
};

#endif //PROJECTSKYLAKE_RULES_H
