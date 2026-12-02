#ifndef PROJECTSKYLAKE_COMMANDS_H
#define PROJECTSKYLAKE_COMMANDS_H
#include "game/core/ids.h"
#include "game/core/types.h"

#include <variant>
#include <vector>

// Represents the units or positions selected for an ability.
struct AbilityTarget {
    std::vector<GridPosition> m_tiles;
    std::vector<CombatantID>  m_combatants;
};

// Requests moving a combatant to a destination tile.
struct MoveCommand {
    CombatantID  m_actor;
    GridPosition m_destination;
};

// Requests an attack by one combatant against another.
struct AttackCommand {
    CombatantID m_actor;
    CombatantID m_target;
};

// Requests using a specific ability with a proposed target.
struct UseAbilityCommand {
    CombatantID   m_actor;
    AbilityID     m_ability;
    AbilityTarget m_target;
};

// Requests ending the specified combatant's turn.
struct EndTurnCommand {
    CombatantID m_actor;
};

// Requests a wait action for the specified combatant.
struct WaitCommand {
    CombatantID m_actor;
};

// Requests an interaction at a battlefield position.
struct InteractCommand {
    CombatantID  m_actor;
    GridPosition m_position;
};

using BattleCommand = std::variant<MoveCommand, AttackCommand, UseAbilityCommand, EndTurnCommand, WaitCommand, InteractCommand>;

#endif //PROJECTSKYLAKE_COMMANDS_H
