#ifndef PROJECTSKYLAKE_SKILLS_H
#define PROJECTSKYLAKE_SKILLS_H
#include "game/core/ids.h"
#include "game/core/results.h"

#include <set>
#include <vector>

// Represents one unlockable skill and its prerequisites.
struct SkillNode {
    SkillNodeID              m_id;
    AbilityID                m_ability;
    std::vector<SkillNodeID> m_prerequisites;
    std::int32_t             m_point_cost{1};
};

// Stores generated skill nodes and validates their relationship to one another.
struct SkillTree {
    std::vector<SkillNode> m_nodes;
    // Checks the skill tree's node IDs and prerequisite relationships.
    Result<void>           validate() const;
};

// Tracks unlocked skill nodes and available skill points.
struct SkillTreeProgression {
    std::set<SkillNodeID> m_unlocked;
    std::int32_t          m_available_points{};
};

#endif //PROJECTSKYLAKE_SKILLS_H
