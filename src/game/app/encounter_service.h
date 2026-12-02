#ifndef PROJECTSKYLAKE_ENCOUNTER_SERVICE_H
#define PROJECTSKYLAKE_ENCOUNTER_SERVICE_H

#include "game/core/results.h"
#include "game/generation/encounter_types.h"

struct ServiceContext;
class EncounterGenerator;
struct StartBattleRequest;

// Declares the application boundary for preparing generated encounters.
class EncounterService {
public:
    // Borrows the game context and the encounter generator.
    EncounterService(ServiceContext&, const EncounterGenerator&);
    // Prepares encounter data for a battle request and assigned battle ID.
    Result<GeneratedEncounter> prepare(const StartBattleRequest&, BattleID) const;
private:
    ServiceContext& context_; const EncounterGenerator& generator_;
};

#endif //PROJECTSKYLAKE_ENCOUNTER_SERVICE_H
