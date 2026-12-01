#ifndef PROJECTSKYLAKE_SAVE_MAPPER_H
#define PROJECTSKYLAKE_SAVE_MAPPER_H

#include "dto.h"
#include "game/content/catalog.h"
#include "game/core/results.h"
#include "game/state/game_state.h"

class SaveMapper {
public:
    Result<SaveGameDTO> to_dto(const GameState&, const ContentCatalog&) const;
    Result<GameState>   from_dto(const SaveGameDTO&, const ContentCatalog&) const;

private:
    void require(bool condition, const char* message);

    template <std::size_t N>
    std::size_t index_of(const std::array<std::string_view, N>& names, const std::string& name);

    std::string hex_seed(Seed seed);

    Seed parse_seed(const std::string& text);

    GenerationDTO pack_generation(const GenerationMetadata& metadata);

    GenerationMetadata unpack_generation(const GenerationDTO& dto);

    std::map<std::string, std::int64_t> pack_resources(const ResourceBundle& bundle);

    ResourceBundle unpack_resources(const std::map<std::string, std::int64_t>& amounts);

    StatModifierDTO pack_modifier(const StatModifier& modifier);

    StatModifier unpack_modifier(const StatModifierDTO& dto);

    void validate_resources(const ResourceBundle& resources, const ContentCatalog& content);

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
