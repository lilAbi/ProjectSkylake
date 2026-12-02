#ifndef PROJECTSKYLAKE_CHARACTER_GENERATION_H
#define PROJECTSKYLAKE_CHARACTER_GENERATION_H

#include "game/character/character.h"
#include "game/core/ids.h"
#include "game/core/results.h"
#include "game/core/types.h"

#include <vector>

class ContentCatalog;
class IRandomStream;

// Specifies eligible classes, tier, and generation metadata.
struct CharacterGenerationRequest {
    std::vector<ClassID> m_allowed_classes;
    std::int32_t         m_tier{1};
    GenerationMetadata   m_metadata;
};

// Builds generated characters from class and trait definitions using separate random streams for character data and skills.
class CharacterGenerator {
public:
    // Borrows the catalog used to resolve permitted classes and traits.
    explicit CharacterGenerator(const ContentCatalog& content_catalog) : m_content_catalog(content_catalog) {};
    // Uses default destruction for the character generator.
    ~CharacterGenerator() = default;
    // Generates a character and its skill tree from the request, catalog, and supplied streams.
    Result<GeneratedCharacter> generate(const CharacterGenerationRequest& request, IRandomStream& character_rng_stream, IRandomStream& skill_rng_stream) const;

private:
    const ContentCatalog& m_content_catalog;
};

#endif //PROJECTSKYLAKE_CHARACTER_GENERATION_H
