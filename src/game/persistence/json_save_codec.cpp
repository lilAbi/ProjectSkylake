#include "json_save_codec.h"

namespace nlohmann {
    template <class T>
    struct adl_serializer<std::optional<T>> {
        static void to_json(json& value, const std::optional<T>& item) {
            value = item ? json(*item) : json(nullptr);
        }
        static void from_json(const json& value, std::optional<T>& item) {
            item = value.is_null() ? std::nullopt : std::optional<T>{value.get<T>()};
        }
    };
}

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlayerDTO, m_profile_id, m_display_name, m_master_seed_hex)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GenerationDTO, m_seed_hex, m_content_version, m_generator_version)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StatModifierDTO, m_stat, m_operation, m_source_kind, m_source_key, m_value, m_priority)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SkillNodeDTO, m_id, m_ability, m_prerequisites, m_point_cost)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CharacterDTO, m_id, m_display_name, m_class_id, m_rolled_stats, m_traits, m_skill_nodes, m_unlocked_skills, m_available_skill_points, m_level, m_experience, m_equipment, m_generation)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ItemDTO, m_id, m_definition, m_level, m_affixes, m_generation)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(TeamDTO, m_id, m_name, m_slots)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BuildingDTO, m_id, m_definition, m_level)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IdleAssignmentDTO, m_id, m_team, m_checkpoint_unix_seconds, m_activity)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IdentityCountersDTO, m_next_character, m_next_item, m_next_team, m_next_building, m_next_battle, m_next_receipt, m_next_idle_assignment)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RewardReceiptDTO, m_id, m_battle, m_resources, m_experience, m_items)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RosterDTO, m_characters, m_teams)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(InventoryDTO, m_items, m_capacity)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(WalletDTO, m_balances)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CampDTO, m_buildings)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ProgressionDTO, m_highest_completed, m_region, m_unlocks)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IdleProgressionDTO, m_assignments, m_pending)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SaveGameDTO, m_schema_version, m_content_version, m_saved_at_unix_seconds, m_player, m_roster, m_inventory, m_wallet, m_camp, m_progression, m_idle, m_identities, m_reward_receipts)

Result<std::vector<std::byte>> JSONSaveCodec::encode(const SaveGameDTO& dto) {
    try {
        if (dto.m_schema_version != 1) {
            return Error{
                .m_code = Error_code::unsupported_version,
                .m_message = "Only save schema 1 can be written."
            };
        }
        const auto text = nlohmann::json(dto).dump(2);
        if (text.size() > m_maximum_save_bytes) {
            return Error{
                .m_code = Error_code::capacity_exceeded,
                .m_message = "Save exceeds the 16 MiB limit."
            };
        }
        std::vector<std::byte> bytes(text.size());
        std::memcpy(bytes.data(), text.data(), text.size());
        return bytes;
    } catch (const nlohmann::json::exception& error) {
        return Error{
            .m_code = Error_code::corrupt_save,
            .m_message = error.what()
        };
    }
}

Result<SaveDocument> JSONSaveCodec::decode_document(const std::span<const std::byte> bytes) {
    if (bytes.empty() || bytes.size() > m_maximum_save_bytes) {
        return Error{
            .m_code = Error_code::corrupt_save,
            .m_message = "Save is empty or too large."
        };
    }
    try {
        const std::string text(reinterpret_cast<const char*>(bytes.data()), bytes.size());
        const auto json = this->parse_save(text);
        this->validate_numbers(json);
        if (json.at("m_schema_version") != 1) {
            return Error{
                .m_code = Error_code::unsupported_version,
                .m_message = "Unsupported save schema."
            };
        }
        return SaveDocument{
            .m_schema_version = 1,
            .m_canonical_sections = {
                {"json", text}
            }
        };
    } catch (const nlohmann::json::exception& error) {
        return Error{
            .m_code = Error_code::corrupt_save,
            .m_message = error.what()
        };
    } catch (const std::runtime_error& error) {
        return Error{
            .m_code = Error_code::corrupt_save,
            .m_message = error.what()
        };
    }
}

Result<SaveGameDTO> JSONSaveCodec::decode_current(const SaveDocument& document) {
    if (document.m_schema_version != 1 || !document.m_canonical_sections.contains("json")) {
        return Error{
            .m_code = Error_code::unsupported_version,
            .m_message = "Unsupported save document."
        };
    }
    try {
        const auto& text = document.m_canonical_sections.at("json");
        if (text.size() > m_maximum_save_bytes) {
            return Error{
                .m_code = Error_code::corrupt_save,
                .m_message = "Save is too large."
            };
        }
        const auto json = this->parse_save(text);
        this->validate_numbers(json);
        if (json.at("m_schema_version") != 1) {
            return Error{
                .m_code = Error_code::unsupported_version,
                .m_message = "Unsupported save schema."
            };
        }
        return json.get<SaveGameDTO>();
    } catch (const nlohmann::json::exception& error) {
        return Error{
            .m_code = Error_code::corrupt_save,
            .m_message = error.what()
        };
    } catch (const std::runtime_error& error) {
        return Error{
            .m_code = Error_code::corrupt_save,
            .m_message = error.what()
        };
    }
}

Result<SaveMetadata> JSONSaveCodec::read_metadata(SaveSlot slot, std::span<const std::byte> bytes) {
    const auto document = this->decode_document(bytes);
    if (const auto* error = std::get_if<Error>(&document)) {
        return *error;
    }
    const auto result = decode_current(std::get<SaveDocument>(document));
    if (const auto* error = std::get_if<Error>(&result)) {
        return *error;
    }
    const auto& dto = std::get<SaveGameDTO>(result);
    return SaveMetadata{
        .m_slot = slot,
        .m_saved_at = std::chrono::sys_seconds{std::chrono::seconds{dto.m_saved_at_unix_seconds}},
        .m_profile_id = dto.m_player.m_profile_id,
        .m_highest_completed = FloorNumber{
            .m_value = dto.m_progression.m_highest_completed
        }
    };
}

nlohmann::json JSONSaveCodec::parse_save(const std::string& text) {
    std::vector<std::set<std::string>> objects;
    return nlohmann::json::parse(
        text,
        [&objects](const int depth, const nlohmann::json::parse_event_t event, const nlohmann::json& value) {
            if (depth > 64) {
                throw std::runtime_error("Save nesting exceeds 64 levels");
            }
            if (event == nlohmann::json::parse_event_t::object_start) {
                objects.emplace_back();
            } else if (event == nlohmann::json::parse_event_t::key) {
                if (objects.empty() || !objects.back().insert(value.get<std::string>()).second) {
                    throw std::runtime_error("Duplicate JSON save key");
                }
            } else if (event == nlohmann::json::parse_event_t::object_end) {
                objects.pop_back();
            }
            return true;
        }
    );
}

void JSONSaveCodec::validate_numbers(const nlohmann::json& value, const std::string& field) {
    if (value.is_object()) {
        for (const auto& [key, child] : value.items()) {
            validate_numbers(child, key);
        }
    } else if (value.is_array()) {
        for (const auto& child : value) {
            validate_numbers(child, field);
        }
    } else if (value.is_number()) {
        if (!value.is_number_integer() ||
            (value.is_number_unsigned() && value.get<std::uint64_t>() > static_cast<std::uint64_t>(INT64_MAX))) {
            throw std::runtime_error("Save numbers must be representable integers");
        }
        const auto number = value.get<std::int64_t>();
        if (field == "m_level" || field == "m_point_cost" || field == "m_available_skill_points" || field == "m_priority") {
            if (number < INT32_MIN || number > INT32_MAX) {
                throw std::runtime_error("Save integer is out of range");
            }
        }
        if ((field == "m_schema_version" || field == "m_generator_version") && (number < 0 || number > UINT32_MAX)) {
            throw std::runtime_error("Save version is out of range");
        }
    }
}