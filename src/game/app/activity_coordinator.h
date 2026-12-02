#ifndef PROJECTSKYLAKE_ACTIVITY_COORDINATOR_H
#define PROJECTSKYLAKE_ACTIVITY_COORDINATOR_H

#include "requests.h"
#include "game/core/results.h"
#include "game/core/types.h"

#include <optional>

struct Revision;
class BattleApplicationService;
class ProgressionService;
class RosterService;

enum class Activity_kind {
    camp,
    battle
};

enum class Screen_kind {
    roster,
    summon,
    crafting
};

// Carries the planned destination and any battle data needed by scene navigation.
struct NavigationPlan {
    Activity_kind                     m_activity;
    std::optional<StartBattleRequest> m_battle_request;
    Revision                          m_expected_revision;
};

// Declares how requests to enter camp or battle become revision-aware navigation plans.
class ActivityCoordinator {
public:
    // Borrows the progression, roster, and battle services used to plan navigation.
    ActivityCoordinator(ProgressionService& progression_service, RosterService& roster_service, BattleApplicationService& battle_application_service)
        : m_progression_service(progression_service), m_roster_service(roster_service), m_battle_application_service(battle_application_service) {};
    // Plans a return to camp using the caller's expected revision.
    Result<NavigationPlan> plan_camp(Revision) const;
    // Plans battle navigation from an encounter request and expected revision.
    Result<NavigationPlan> plan_battle(const StartBattleRequest&, Revision) const;

private:
    ProgressionService&       m_progression_service;
    RosterService&            m_roster_service;
    BattleApplicationService& m_battle_application_service;
};

#endif //PROJECTSKYLAKE_ACTIVITY_COORDINATOR_H
