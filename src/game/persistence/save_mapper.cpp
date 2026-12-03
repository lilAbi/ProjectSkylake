#include "save_mapper.h"

struct GameState;
Result<SaveGameDTO> SaveMapper::to_dto(const GameState& state, const ContentCatalog& content) {
    try {
        this->validate_state(state, content);
        SaveGameDTO dto;
        dto.m_content_version = content.content_version();
        dto.m_saved_at_unix_seconds = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now()).time_since_epoch().count();
        dto.m_player = {
            .m_profile_id = state.m_profile.m_profile_id,
            .m_display_name = state.m_profile.m_display_name,
            .m_master_seed_hex = this->hex_seed(state.m_profile.m_master_seed)
        };
        for (const auto& [id, character] : state.m_roster.m_characters) {
            CharacterDTO item;
            item.m_id = id.m_value;
            item.m_display_name = character.m_generated.m_display_name;
            item.m_class_id = character.m_generated.m_class_id.m_value;
            for (std::size_t index = 0; index < stat_names.size(); ++index) {
                item.m_rolled_stats.emplace(stat_names[index], character.m_generated.m_rolled_stats.m_values[index]);
            }
            for (const auto& trait : character.m_generated.m_traits) {
                item.m_traits.push_back(trait.m_value);
            }
            for (const auto& node : character.m_generated.m_skill_tree.m_nodes) {
                SkillNodeDTO skill{
                    .m_id = node.m_id.m_value,
                    .m_ability = node.m_ability.m_value,
                    .m_prerequisites = {},
                    .m_point_cost = node.m_point_cost
                };
                for (const auto prerequisite : node.m_prerequisites) {
                    skill.m_prerequisites.push_back(prerequisite.m_value);
                }
                item.m_skill_nodes.push_back(std::move(skill));
            }
            for (const auto node : character.m_progression.m_skills.m_unlocked) {
                item.m_unlocked_skills.push_back(node.m_value);
            }
            item.m_available_skill_points = character.m_progression.m_skills.m_available_points;
            item.m_level = character.m_progression.m_level;
            item.m_experience = character.m_progression.m_experience;
            for (const auto& [slot, id_value] : character.m_equipment.m_slots) {
                item.m_equipment.emplace(slot_names[static_cast<std::size_t>(slot)], id_value.m_value);
            }
            item.m_generation = this->pack_generation(character.m_generated.m_generation);
            dto.m_roster.m_characters.push_back(std::move(item));
        }
        for (const auto& [id, team] : state.m_teams.m_teams) {
            TeamDTO item{id.m_value, team.m_name, {}};
            for (const auto& member : team.m_slots) {
                item.m_slots.push_back(member ? std::optional<std::int64_t>{member->m_value} : std::nullopt);
            }
            dto.m_roster.m_teams.push_back(std::move(item));
        }
        dto.m_inventory.m_capacity = state.m_inventory.m_capacity;
        for (const auto& [id, item] : state.m_inventory.m_items) {
            ItemDTO saved{
                .m_id = id.m_value,
                .m_definition = item.m_definition.m_value,
                .m_level = item.m_level,
                .m_affixes = {},
                .m_generation = this->pack_generation(item.m_generation)
            };
            for (const auto& modifier : item.m_affixes) {
                saved.m_affixes.push_back(this->pack_modifier(modifier));
            }
            dto.m_inventory.m_items.push_back(std::move(saved));
        }
        dto.m_wallet.m_balances = pack_resources(state.m_wallet.get_snapshot());
        for (const auto& [id, building] : state.m_camp.m_buildings) {
            dto.m_camp.m_buildings.push_back(
                BuildingDTO{
                    .m_id = id.m_value,
                    .m_definition = building.m_definition.m_value,
                    .m_level = building.m_level
                }
            );
        }
        dto.m_progression.m_highest_completed = state.m_progression.m_highest_completed.m_value;
        dto.m_progression.m_region = state.m_progression.m_region.m_value;
        for (const auto& unlock : state.m_progression.m_unlocks) {
            dto.m_progression.m_unlocks.push_back(unlock.m_value);
        }
        for (const auto& assignment : state.m_idle.m_assignments) {
            dto.m_idle.m_assignments.push_back(
                IdleAssignmentDTO{
                    .m_id = assignment.m_id.m_value,
                    .m_team = assignment.m_team_id.m_value,
                    .m_checkpoint_unix_seconds = assignment.m_checkpoint.time_since_epoch().count(),
                    .m_activity = assignment.m_activity.m_value
                }
            );
        }
        dto.m_idle.m_pending = pack_resources(state.m_idle.m_pending);
        const auto& c = state.m_identities;
        dto.m_identities = {
            .m_next_character = c.m_next_character,
            .m_next_item = c.m_next_item,
            .m_next_team = c.m_next_team, .m_next_building = c.m_next_building, .m_next_battle = c.m_next_battle, .m_next_receipt = c.m_next_receipt, .m_next_idle_assignment = c.m_next_idle_assignment};
        for (const auto& [battle, receipt] : state.m_settled_battles) {
            RewardReceiptDTO item{receipt.m_id.m_value, battle.m_value, pack_resources(receipt.m_resources), {}, {}};
            for (const auto& [id, amount] : receipt.m_experience) {
                item.m_experience.emplace(id.m_value, amount);
            }
            for (const auto id : receipt.m_items) {
                item.m_items.push_back(id.m_value);
            }
            dto.m_reward_receipts.push_back(std::move(item));
        }
        return dto;
    } catch (const Error& error) {
        return error;
    }
}

Result<GameState> SaveMapper::from_dto(const SaveGameDTO&, const ContentCatalog&) const {
}

void SaveMapper::require(bool condition, const char* message) {
    if (!condition) {
        throw Error{
            .m_code = Error_code::corrupt_save,
            .m_message = message
        };
    }
}

template <std::size_t N>
std::size_t SaveMapper::index_of(const std::array<std::string_view, N>& names, const std::string& name) {
    const auto found = std::find(names.begin(), names.end(), name);
    this->require(found != names.end(), "Unknown saved enum name.");
    return static_cast<std::size_t>(found - names.begin());
}

std::string SaveMapper::hex_seed(Seed seed) {
    char       buffer[16];
    const auto result = std::to_chars(buffer, buffer + sizeof(buffer), seed.m_value, 16);
    return std::string(buffer, result.ptr);
}

Seed SaveMapper::parse_seed(const std::string& text) {
    this->require(!text.empty() && text.size() <= 16, "Invalid saved seed.");
    std::uint64_t seed{};
    const auto    result = std::from_chars(text.data(), text.data() + text.size(), seed, 16);
    this->require((result.ec == std::errc{}) && (result.ptr == text.data() + text.size()), "Invalid saved seed.");
    return Seed{seed};
}

GenerationDTO SaveMapper::pack_generation(const GenerationMetadata& metadata) {
    return GenerationDTO{
        .m_seed_hex = this->hex_seed(metadata.m_seed),
        .m_content_version = metadata.m_content_version,
        .m_generator_version = metadata.m_generator_version
    };
}

GenerationMetadata SaveMapper::unpack_generation(const GenerationDTO& dto) {
    return GenerationMetadata{
        .m_seed = this->parse_seed(dto.m_seed_hex),
        .m_generator_version = dto.m_generator_version,
        .m_content_version = dto.m_content_version
    };
}

std::map<std::string, std::int64_t> SaveMapper::pack_resources(const ResourceBundle& bundle) {
    std::map<std::string, std::int64_t> result;
    for (const auto& [id, amount] : bundle.m_amounts) {
        result.emplace(id.m_value, amount);
    }
    return result;
}

ResourceBundle SaveMapper::unpack_resources(const std::map<std::string, std::int64_t>& amounts) {
    ResourceBundle result;
    for (const auto& [id, amount] : amounts) {
        result.m_amounts.emplace(ResourceID{id}, amount);
    }
    return result;
}

StatModifierDTO SaveMapper::pack_modifier(const StatModifier& modifier) {
    this->require(
        static_cast<std::size_t>(modifier.m_stat) < stat_names.size() && static_cast<std::size_t>(modifier.m_operation) < operation_names.size(),
        "Invalid modifier enum."
    );
    return StatModifierDTO{
        .m_stat = std::string(stat_names[static_cast<std::size_t>(modifier.m_stat)]),
        .m_operation = std::string(operation_names[static_cast<std::size_t>(modifier.m_operation)]),
        .m_source_kind = modifier.m_source.m_kind,
        .m_source_key = modifier.m_source.m_stable_key,
        .m_value = modifier.m_value,
        .m_priority = modifier.m_priority
    };
}

StatModifier SaveMapper::unpack_modifier(const StatModifierDTO& dto) {
    return StatModifier{
        .m_stat = static_cast<Stat_type>(this->index_of(stat_names, dto.m_stat)),
        .m_operation = static_cast<Modifier_operation>(this->index_of(operation_names, dto.m_operation)),
        .m_value = dto.m_value,
        .m_priority = dto.m_priority,
        .m_source = {
            .m_kind = dto.m_source_kind,
            .m_stable_key = dto.m_source_key
        }
    };
}

void SaveMapper::validate_resources(const ResourceBundle& resources, const ContentCatalog& content) {
    for (const auto& [id, amount] : resources.m_amounts) {
        this->require(content.find(id) && amount >= 0, "Unknown resource or negative saved amount.");
    }
}

void SaveMapper::validate_state(const GameState& state, const ContentCatalog& content) {
    this->require(!state.m_profile.m_profile_id.empty() && !state.m_profile.m_display_name.empty(), "Save has no active profile.");
    this->require(state.m_inventory.m_capacity >= 0 && state.m_inventory.m_items.size() <= static_cast<std::uint64_t>(state.m_inventory.m_capacity), "Invalid inventory capacity.");
    this->validate_resources(state.m_wallet.get_snapshot(), content);
    this->validate_resources(state.m_idle.m_pending, content);
    const auto& counters = state.m_identities;
    this->require(
        counters.m_next_character > 0 &&
            counters.m_next_item > 0 &&
            counters.m_next_team > 0 &&
            counters.m_next_building > 0 &&
            counters.m_next_battle > 0 &&
            counters.m_next_receipt > 0 &&
            counters.m_next_idle_assignment > 0,
        "Invalid identity counters."
    );
    std::set<ItemID> equipped;
    for (const auto& [id, character] : state.m_roster.m_characters) {
        const auto& generated = character.m_generated;
        const auto& progression = character.m_progression;
        this->require(id == character.m_id && id.m_value > 0 && id.m_value < counters.m_next_character, "Invalid character ID/counter.");
        this->require(content.find(generated.m_class_id) && !generated.m_display_name.empty(), "Invalid saved character class/name.");
        this->require(generated.m_generation.m_generator_version > 0 && !generated.m_generation.m_content_version.empty(), "Invalid character generation metadata.");
        this->require(progression.m_level >= 1 && progression.m_experience >= 0 && progression.m_skills.m_available_points >= 0, "Invalid character progression.");
        for (const auto value : generated.m_rolled_stats.m_values) {
            this->require(value >= 0, "Negative saved stat.");
        }
        std::set<TraitID> traits;
        for (const auto& trait : generated.m_traits) {
            this->require(content.find(trait) && traits.insert(trait).second, "Invalid or duplicate saved trait.");
        }
        for (const auto& trait : traits) {
            for (const auto& excluded : content.find(trait)->m_excludes) {
                this->require(!traits.contains(excluded), "Mutually exclusive saved traits.");
            }
        }
        this->require(!std::holds_alternative<Error>(generated.m_skill_tree.validate()), "Invalid saved skill tree.");
        std::set<SkillNodeID> nodes;
        for (const auto& node : generated.m_skill_tree.m_nodes) {
            this->require(content.find(node.m_ability), "Unknown saved ability.");
            nodes.insert(node.m_id);
            if (progression.m_skills.m_unlocked.contains(node.m_id)) {
                for (const auto prerequisite : node.m_prerequisites) {
                    this->require(progression.m_skills.m_unlocked.contains(prerequisite), "Unlocked skill has a locked prerequisite.");
                }
            }
        }
        for (const auto node : progression.m_skills.m_unlocked) {
            this->require(nodes.contains(node), "Unlocked skill node is missing.");
        }
        for (const auto& [slot, item] : character.m_equipment.m_slots) {
            this->require(
                static_cast<std::size_t>(slot) < slot_names.size() &&
                    state.m_inventory.m_items.contains(item) &&
                    equipped.insert(item).second,
                "Invalid or multiply equipped item."
            );
        }
    }
    for (const auto& [id, item] : state.m_inventory.m_items) {
        const auto* definition = content.find(item.m_definition);
        this->require(
            id == item.m_id &&
                id.m_value > 0 &&
                id.m_value < counters.m_next_item &&
                definition,
            "Invalid item ID/definition/counter."
        );
        this->require(
            item.m_level >= 1 &&
                item.m_level <= definition->m_maximum_level &&
                item.m_generation.m_generator_version > 0 &&
                !item.m_generation.m_content_version.empty(),
            "Invalid saved item level/metadata."
        );
        for (const auto& modifier : item.m_affixes) {
            (void)this->pack_modifier(modifier);
        }
    }
    for (const auto& [id, team] : state.m_teams.m_teams) {
        this->require(
            id == team.m_id &&
                id.m_value > 0 &&
                id.m_value < counters.m_next_team,
            "Invalid team ID/counter."
        );
        this->require(
            !team.m_name.empty() &&
                team.m_name.size() <= 64 &&
                team.m_name.find_first_not_of(" \t\r\n") != std::string::npos &&
                !team.m_slots.empty() &&
                team.m_slots.size() <= 8,
            "Invalid saved team name/size."
        );
        std::set<CharacterID> members;
        for (const auto& member : team.m_slots) {
            this->require(
                !member ||
                    (state.m_roster.m_characters.contains(*member) &&
                     members.insert(*member).second),
                "Invalid or duplicate team member."
            );
        }
    }
    for (const auto& [id, building] : state.m_camp.m_buildings) {
        const auto* definition = content.find(building.m_definition);
        this->require(
            id == building.m_id &&
                id.m_value > 0 &&
                id.m_value < counters.m_next_building &&
                definition,
            "Invalid building ID/definition/counter."
        );
        this->require(
            building.m_level >= 1 && building.m_level <= definition->m_maximum_level,
            "Invalid building level."
        );
    }
    this->require(
        state.m_progression.m_highest_completed.m_value >= 0 &&
            (state.m_progression.m_region.m_value.empty() || content.find(state.m_progression.m_region)),
        "Invalid saved progression."
    );
    for (const auto& unlock : state.m_progression.m_unlocks) {
        this->require(!unlock.m_value.empty(), "Empty saved unlock.");
    }
    std::set<IdleAssignmentID> assignments;
    std::set<TeamID>           assigned_teams;
    std::set<CharacterID>      assigned_characters;
    for (const auto& assignment : state.m_idle.m_assignments) {
        this->require(assignment.m_id.m_value > 0 && assignment.m_id.m_value < counters.m_next_idle_assignment && assignments.insert(assignment.m_id).second && state.m_teams.m_teams.contains(assignment.m_team_id) && assigned_teams.insert(assignment.m_team_id).second && content.find(assignment.m_activity), "Invalid idle assignment.");
        for (const auto& member : state.m_teams.m_teams.at(assignment.m_team_id).m_slots) {
            this->require(!member || assigned_characters.insert(*member).second, "A character has overlapping idle assignments.");
        }
    }
    std::set<ReceiptID> receipts;
    for (const auto& [battle, receipt] : state.m_settled_battles) {
        this->require(
            battle == receipt.m_battle &&
                battle.m_value > 0 &&
                battle.m_value < counters.m_next_battle &&
                receipt.m_id.m_value > 0 &&
                receipt.m_id.m_value < counters.m_next_receipt &&
                receipts.insert(receipt.m_id).second,
            "Invalid settlement ID/counter."
        );
        this->validate_resources(receipt.m_resources, content);
        for (const auto& [id, amount] : receipt.m_experience) {
            this->require(id.m_value > 0 && amount >= 0, "Invalid reward experience.");
        }
        for (const auto item : receipt.m_items) {
            this->require(
                item.m_value > 0 && item.m_value < counters.m_next_item,
                "Invalid reward item ID."
            );
        }
    }
}