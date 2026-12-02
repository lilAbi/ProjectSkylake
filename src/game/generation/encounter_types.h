#ifndef PROJECTSKYLAKE_ENCOUNTER_TYPES_H
#define PROJECTSKYLAKE_ENCOUNTER_TYPES_H

#include "game/character/stats.h"
#include "game/content/definitions.h"
#include "game/core/ids.h"
#include "game/core/types.h"

#include <vector>

// Specifies the floor, region, tier, and generation metadata for an encounter.
struct EncounterGenerationRequest {
    FloorNumber        m_floor;
    RegionID           m_region;
    std::int32_t       m_tier{1};
    GenerationMetadata m_metadata;
};

// Pairs an enemy definition with its starting position and stats.
struct EnemySpawn {
    EnemyID      m_definition;
    GridPosition m_position;
    StatBlock    m_stats;
};

// Carries the selected encounter definition, initial spawns, and generation metadata.
struct GeneratedEncounter {
    EncounterDefinition     m_definition;
    FloorNumber             m_floor;
    std::vector<EnemySpawn> m_enemies;
    GenerationMetadata      m_generation;
};

#endif //PROJECTSKYLAKE_ENCOUNTER_TYPES_H
