#ifndef PROJECTSKYLAKE_COMBAT_AI_H
#define PROJECTSKYLAKE_COMBAT_AI_H

#include "commands.h"
#include "game/core/results.h"

class ContentCatalog;
class IRandomStream;
struct BattleState;

// Defines how an automated combatant chooses its next command.
class ICombatAI {
public:
    // Allows destruction through the base interface.
    virtual ~ICombatAI() = default;
    // Chooses a command from the current state, available content, and random stream.
    virtual Result<BattleCommand> choose_action(const BattleState&, const ContentCatalog&, IRandomStream&) const = 0;
};

#endif //PROJECTSKYLAKE_COMBAT_AI_H
