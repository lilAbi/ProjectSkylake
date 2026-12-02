#ifndef PROJECTSKYLAKE_CHARACTER_PROGRESSION_SERVICE_H
#define PROJECTSKYLAKE_CHARACTER_PROGRESSION_SERVICE_H

#include "game/core/ids.h"
#include "game/core/results.h"

struct ServiceContext;

// Declares character level and skill progression operations.
class CharacterProgressionService {
public:
    // Borrows the shared context used to access the active game state.
    explicit CharacterProgressionService(ServiceContext& context) : m_context(context) {};
    // Uses default destruction for the character progression service.
    ~CharacterProgressionService() = default;
    // Requests unlocking a skill node for a character.
    Result<void> unlock_skill(CharacterID, SkillNodeID);
    // Requests a level increase for a character.
    Result<void> level_up(CharacterID);

private:
    ServiceContext& m_context;
};

#endif //PROJECTSKYLAKE_CHARACTER_PROGRESSION_SERVICE_H
