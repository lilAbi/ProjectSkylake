#ifndef PROJECTSKYLAKE_ENCOUNTER_GENERATION_H
#define PROJECTSKYLAKE_ENCOUNTER_GENERATION_H
#include "game/core/results.h"

class ContentCatalog;
class IRandomStream;
struct EncounterGenerationRequest;

// Declares the generation of runtime encounter data from content definitions.
class EncounterGenerator {
public:
    // Borrows the catalog used to resolve encounter definitions.
    explicit EncounterGenerator(const ContentCatalog& content_catalog) : m_content_catalog(content_catalog) {};
    // Uses default destruction for the encounter generator.
    ~EncounterGenerator() = default;
    // Produces encounter data for the given request, catalog, and random stream.
    Result<GeneratedEncounter> generate(const EncounterGenerationRequest&, IRandomStream&) const;

private:
    const ContentCatalog& m_content_catalog;
};

#endif //PROJECTSKYLAKE_ENCOUNTER_GENERATION_H
