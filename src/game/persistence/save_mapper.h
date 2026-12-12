#ifndef PROJECTSKYLAKE_SAVE_MAPPER_H
#define PROJECTSKYLAKE_SAVE_MAPPER_H

#include "dto.h"
#include "game/content/catalog.h"
#include "game/core/results.h"
#include "game/state/game_state.h"

#include <source_location>

// Converts between live game state and persistence DTOs, validating against the content catalog.
class SaveMapper {
public:
    // Validates and maps game state into the persistence DTO.
    Result<SaveGameDTO> to_dto(const GameState& game_state, const ContentCatalog& content_catalog);
    // Reconstructs and validates game state from the persistence DTO.
    Result<GameState>   from_dto(const SaveGameDTO& dto, const ContentCatalog& content_catalog);

private:
    // Throws with the supplied message when a mapping invariant fails.
    void require(bool condition, const char* message,
                 std::source_location location = std::source_location::current());

    // Returns the enum name's index in the supplied table or rejects an unknown name.
    template <std::size_t N>
    std::size_t index_of(const std::array<std::string_view, N>& names, const std::string& name);

    // Formats the seed as hexadecimal text for persistence.
    std::string hex_seed(Seed seed);

    // Converts hexadecimal save text back into a seed.
    Seed parse_seed(const std::string& text);

    // Maps runtime generation metadata to its persisted representation.
    GenerationDTO pack_generation(const GenerationMetadata& metadata);

    // Reconstructs generation metadata from the save DTO.
    GenerationMetadata unpack_generation(const GenerationDTO& dto);

    // Converts resource IDs and amounts to the save map.
    std::map<std::string, std::int64_t> pack_resources(const ResourceBundle& bundle);

    // Rebuilds typed resource IDs and amounts from the save map.
    ResourceBundle unpack_resources(const std::map<std::string, std::int64_t>& amounts);

    // Converts a runtime stat modifier to its persisted representation.
    StatModifierDTO pack_modifier(const StatModifier& modifier);

    // Reconstructs a stat modifier from its save DTO.
    StatModifier unpack_modifier(const StatModifierDTO& dto);

    // Checks resource amounts and IDs against the catalog.
    void validate_resources(const ResourceBundle& resources, const ContentCatalog& content);

    // Checks saveable state and its references before it crosses the persistence boundary.
    void validate_state(const GameState& state, const ContentCatalog& content);

private:
    const std::array<std::string_view, 8> stat_names{
        "strength", "agility", "vitality", "intelligence", "max_hp", "attack", "defense", "speed"
    };
    const std::array<std::string_view, 11> slot_names{
        "main_hand", "off_hand", "helmet", "chest", "gloves", "pants", "boots", "ear_ring_1", "ear_ring_2", "accessory_1", "accessory_2"
    };
    const std::array<std::string_view, 4> operation_names{
        "flat_add", "additive_percent", "scale", "base_override"
    };
};

#endif //PROJECTSKYLAKE_SAVE_MAPPER_H
