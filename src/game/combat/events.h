#ifndef PROJECTSKYLAKE_EVENTS_H
#define PROJECTSKYLAKE_EVENTS_H

#include "battle_state.h"
#include "commands.h"
#include "game/core/ids.h"
#include "game/core/types.h"

#include <variant>
#include <vector>

// Records a combatant's move between grid positions.
struct ActorMoved {
    CombatantID               m_actor;
    std::vector<GridPosition> m_path;
};

// Records the start of an ability action and its target.
struct AbilityStarted {
    CombatantID   m_actor;
    AbilityID     m_ability;
    AbilityTarget m_target;
};

// Records the damage dealt to a combatant.
struct DamageApplied {
    CombatantID  m_source;
    CombatantID  m_target;
    std::int64_t m_amount{};
    std::int64_t m_old_hp{};
    std::int64_t m_new_hp{};
};

// Records the healing applied to a combatant.
struct HealingApplied {
    CombatantID  m_target;
    std::int64_t m_amount{};
    std::int64_t m_old_hp{};
    std::int64_t m_new_hp{};
};

// Records the application of a status effect to a combatant.
struct StatusApplied {
    CombatantID    m_target;
    StatusInstance m_status;
};

// Identifies a combatant killed during battle.
struct CombatantKilled {
    CombatantID m_actor;
};

// Records the end of a combatant's turn.
struct TurnEnded {
    CombatantID  m_actor;
    std::int32_t m_turn{};
};

using BattleEventPayload = std::variant<ActorMoved, AbilityStarted, DamageApplied, HealingApplied, StatusApplied, CombatantKilled, TurnEnded>;

// Pairs a combat event payload with its sequence number.
struct BattleEvent {
    std::int64_t       m_sequence{};
    BattleEventPayload m_payload;
};

#endif //PROJECTSKYLAKE_EVENTS_H
