#ifndef PROJECTSKYLAKE_REQUESTS_H
#define PROJECTSKYLAKE_REQUESTS_H

#include "game/combat/battle_results.h"
#include "game/combat/battle_snapshot.h"
#include "game/core/ids.h"
#include "game/core/types.h"
#include "game/economy/resources.h"
#include "game/economy/rewards.h"

#include <vector>

// Specifies the banner and number of pulls to perform.
struct SummonRequest {
    BannerID     m_banner;
    std::int32_t m_count{1};
};

// Reports the summoned character IDs, resources spent, revision, and notification status.
struct SummonResult {
    std::vector<CharacterID> m_characters;
    ResourceCost             m_spent;
    Revision                 m_revision;
    bool                     m_notification_queued{};
};

// Specifies the recipe and desired crafting quantity.
struct CraftRequest {
    RecipeID     m_recipe;
    std::int32_t m_quantity{1};
};

// Reports crafted item IDs, resources spent, and the resulting revision.
struct CraftResult {
    std::vector<ItemID> m_items;
    ResourceCost        m_spent;
    Revision            m_revision;
};

// Specifies the team, floor, and region for a new battle.
struct StartBattleRequest {
    TeamID      m_team;
    FloorNumber m_floor;
    RegionID    m_region;
};

// Returns the battle identity and initial snapshot to the caller.
struct BattleStart {
    BattleID       m_battle;
    BattleSnapshot m_snapshot;
};

// Combines a command result with a reward receipt when the command settles the battle.
struct BattleExecution {
    BattleCommandResult          m_command;
    std::optional<RewardReceipt> m_settlement;
};

// Supplies the profile identity, display name, master seed, and starting balances.
struct NewGameRequest {
    std::string    m_profile_id;
    std::string    m_display_name;
    Seed           m_master_seed;
    ResourceBundle m_starting_resources;
};

#endif //PROJECTSKYLAKE_REQUESTS_H
