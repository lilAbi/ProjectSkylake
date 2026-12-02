#ifndef PROJECTSKYLAKE_GAME_STATE_H
#define PROJECTSKYLAKE_GAME_STATE_H

#include "roster_state.h"
#include "game/core/ids.h"
#include "game/core/types.h"
#include "game/economy/rewards.h"
#include "game/items/item.h"
#include "game/roster/team.h"

#include <map>
#include <set>
#include <vector>
#include <chrono>

// Holds owned item instances and inventory capacity.
struct InventoryState {
    std::map<ItemID, ItemInstance> m_items;
    std::int64_t                   m_capacity{100};
};

// Holds the teams configured in the active profile.
struct TeamState {
    std::map<TeamID, Team> m_teams;
};

// Represents a constructed camp building and its current level.
struct BuildingInstance {
    BuildingID           m_id;
    BuildingDefinitionID m_definition;
    std::int32_t         m_level{1};
};

// Holds the active profile's camp buildings.
struct CampState {
    std::map<BuildingID, BuildingInstance> m_buildings;
};

// Tracks floor completion, region progress, and unlocks.
struct ProgressionState {
    FloorNumber        m_highest_completed{0};
    RegionID           m_region;
    std::set<UnlockID> m_unlocks;
};

// Records the team, activity, and timing for an idle assignment.
struct IdleAssignment {
    IdleAssignmentID         m_id;
    TeamID                   m_team_id;
    IdleActivityID           m_activity;
    std::chrono::sys_seconds m_checkpoint;
};

// Holds idle assignments and accumulated resources.
struct IdleProgressionState {
    std::vector<IdleAssignment> m_assignments;
    ResourceBundle              m_pending;
};

// Identifies the player profile and holds the master random seed.
struct PlayerProfile {
    std::string m_profile_id;
    std::string m_display_name;
    Seed        m_master_seed;
};

// Holds the counters used to issue new runtime entity IDs.
struct IdentityCounters {
    std::int64_t m_next_character{1};
    std::int64_t m_next_item{1};
    std::int64_t m_next_team{1};
    std::int64_t m_next_building{1};
    std::int64_t m_next_battle{1};
    std::int64_t m_next_receipt{1};
    std::int64_t m_next_idle_assignment{1};
};

// Aggregates the active profile's persistent gameplay state.
struct GameState {
    PlayerProfile                     m_profile{};
    RosterState                       m_roster{};
    InventoryState                    m_inventory{};
    TeamState                         m_teams{};
    ResourceWallet                    m_wallet{};
    CampState                         m_camp{};
    ProgressionState                  m_progression{};
    IdleProgressionState              m_idle{};
    IdentityCounters                  m_identities{};
    std::map<BattleID, RewardReceipt> m_settled_battles{};
};

#endif //PROJECTSKYLAKE_GAME_STATE_H
