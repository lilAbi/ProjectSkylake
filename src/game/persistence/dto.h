#ifndef PROJECTSKYLAKE_DTO_H
#define PROJECTSKYLAKE_DTO_H

#include <string>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

// Stores profile identity and seed in the save schema.
struct PlayerDTO {
    std::string m_profile_id;
    std::string m_display_name;
    std::string m_master_seed_hex;
};

// Stores the seed and version information needed to identify generated content.
struct GenerationDTO {
    std::string   m_seed_hex;
    std::string   m_content_version;
    std::uint32_t m_generator_version{1};
};

// Stores a stat modifier in save-schema types.
struct StatModifierDTO {
    std::string  m_stat;
    std::string  m_operation;
    std::string  m_source_kind;
    std::string  m_source_key;
    std::int64_t m_value{};
    std::int32_t m_priority{};
};

// Stores a generated skill node and its prerequisite IDs.
struct SkillNodeDTO {
    std::int64_t              m_id{};
    std::string               m_ability;
    std::vector<std::int64_t> m_prerequisites;
    std::int32_t              m_point_cost{};
};

// Stores an owned character and its persisted progression and equipment.
struct CharacterDTO {
    std::int64_t                        m_id{};
    std::string                         m_display_name;
    std::string                         m_class_id;
    std::map<std::string, std::int64_t> m_rolled_stats;
    std::vector<std::string>            m_traits;
    std::vector<SkillNodeDTO>           m_skill_nodes;
    std::vector<std::int64_t>           m_unlocked_skills;
    std::int32_t                        m_available_skill_points{};
    std::int32_t                        m_level{1};
    std::int64_t                        m_experience{};
    std::map<std::string, std::int64_t> m_equipment;
    GenerationDTO                       m_generation;
};

// Stores an owned item and its generated attributes.
struct ItemDTO {
    std::int64_t                 m_id{};
    std::string                  m_definition;
    std::int32_t                 m_level{1};
    std::vector<StatModifierDTO> m_affixes;
    GenerationDTO                m_generation;
};

// Stores a team and the character IDs in its member slots.
struct TeamDTO {
    std::int64_t                             m_id{};
    std::string                              m_name;
    std::vector<std::optional<std::int64_t>> m_slots;
};

// Stores an existing camp building and its level.
struct BuildingDTO {
    std::int64_t m_id{};
    std::string  m_definition;
    std::int32_t m_level{1};
};

// Stores a team activity assignment and its timestamps.
struct IdleAssignmentDTO {
    std::int64_t m_id{};
    std::int64_t m_team{};
    std::int64_t m_checkpoint_unix_seconds{};
    std::string  m_activity;
};

// Stores the runtime ID counters for restoration on load.
struct IdentityCountersDTO {
    std::int64_t m_next_character{1};
    std::int64_t m_next_item{1};
    std::int64_t m_next_team{1};
    std::int64_t m_next_building{1};
    std::int64_t m_next_battle{1};
    std::int64_t m_next_receipt{1};
    std::int64_t m_next_idle_assignment{1};
};

// Stores an issued reward receipt and its awarded resources and items.
struct RewardReceiptDTO {
    std::int64_t                         m_id{};
    std::int64_t                         m_battle{};
    std::map<std::string, std::int64_t>  m_resources;
    std::map<std::int64_t, std::int64_t> m_experience;
    std::vector<std::int64_t>            m_items;
};

// Stores the character collection for the profile.
struct RosterDTO {
    std::vector<CharacterDTO> m_characters;
    std::vector<TeamDTO>      m_teams;
};

// Stores inventory items and capacity.
struct InventoryDTO {
    std::vector<ItemDTO> m_items;
    std::int64_t         m_capacity{};
};

// Stores resource balances keyed by their saved IDs.
struct WalletDTO {
    std::map<std::string, std::int64_t> m_balances;
};

// Stores the profile's constructed buildings.
struct CampDTO {
    std::vector<BuildingDTO> m_buildings;
};

// Stores floor, region, and unlock progress.
struct ProgressionDTO {
    std::int64_t             m_highest_completed{};
    std::string              m_region;
    std::vector<std::string> m_unlocks;
};

// Stores idle assignments and pending resources.
struct IdleProgressionDTO {
    std::vector<IdleAssignmentDTO>      m_assignments;
    std::map<std::string, std::int64_t> m_pending;
};

// Aggregates all gameplay sections serialized in a save.
struct SaveGameDTO {
    std::uint32_t                 m_schema_version{1};
    std::string                   m_content_version;
    std::int64_t                  m_saved_at_unix_seconds{};
    PlayerDTO                     m_player;
    RosterDTO                     m_roster;
    InventoryDTO                  m_inventory;
    WalletDTO                     m_wallet;
    CampDTO                       m_camp;
    ProgressionDTO                m_progression;
    IdleProgressionDTO            m_idle;
    IdentityCountersDTO           m_identities;
    std::vector<RewardReceiptDTO> m_reward_receipts;
};

#endif //PROJECTSKYLAKE_DTO_H
