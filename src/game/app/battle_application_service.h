#ifndef PROJECTSKYLAKE_BATTLE_APPLICATION_SERVICE_H
#define PROJECTSKYLAKE_BATTLE_APPLICATION_SERVICE_H

#include "requests.h"
#include "game/combat/battle_state.h"
#include "game/combat/commands.h"
#include "game/core/ids.h"
#include "game/core/results.h"
#include "game/economy/rewards.h"

#include <memory>

struct ServiceContext;
class EncounterGenerator;
class RewardGenerator;
struct StartBattleRequest;

// Declares the application-facing battle lifecycle from encounter setup through reward settlement.
class BattleApplicationService {
public:
    // Borrows the runtime context and the encounter and reward generators.
    BattleApplicationService(ServiceContext& context, const EncounterGenerator& encounter_generator, const RewardGenerator& reward_generator)
        : m_context(context), m_encounter_generator(encounter_generator), m_reward_generator(reward_generator) {};
    // Uses default destruction for the battle application service.
    ~BattleApplicationService() = default;
    // Starts a battle from the requested encounter and team.
    Result<BattleStart>               start(const StartBattleRequest&);
    // Returns a copy of the identified battle's current state.
    Result<BattleState>               snapshot(BattleID) const;
    // Queries which tiles the specified combatant can reach.
    Result<std::vector<GridPosition>> reachable(BattleID, CombatantID) const;
    // Resolves a proposed ability target for preview before execution.
    Result<AbilityTarget>             preview_ability(BattleID, CombatantID, const AbilityID&, const AbilityTarget&) const;
    // Submits a battle command against the caller's expected revision.
    Result<BattleExecution>           execute(BattleID, const BattleCommand&, Revision expected);
    // Settles a finished battle and returns its reward receipt.
    Result<RewardReceipt>             settle(BattleID);
    // Requests surrender from the identified battle.
    Result<void>                      surrender(BattleID);
    // Requests cancellation of the identified battle.
    Result<void>                      cancel(BattleID);
    // Returns the active battle ID when a battle is present.
    std::optional<BattleID>           active_battle() const;

private:
    const ServiceContext&     m_context;
    const EncounterGenerator& m_encounter_generator;
    const RewardGenerator&    m_reward_generator;
};

using BattleCoordinator = BattleApplicationService;

#endif //PROJECTSKYLAKE_BATTLE_APPLICATION_SERVICE_H
