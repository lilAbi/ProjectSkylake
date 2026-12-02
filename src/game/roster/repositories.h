#ifndef PROJECTSKYLAKE_REPOSITORIES_H
#define PROJECTSKYLAKE_REPOSITORIES_H

#include "team.h"
#include "game/core/results.h"
#include "game/state/game_state.h"

// Provides lookup and mutation of character instances in a borrowed roster state.
class RosterRepository {
public:
    // Borrows the state containing the character instances.
    explicit RosterRepository(RosterState& roster_state) : m_state(roster_state) {};
    // Looks up a character by ID and returns nullptr if it is absent.
    const CharacterInstance* find(CharacterID character_id) const;
    // Lists the IDs of characters in the roster.
    std::vector<CharacterID> ids() const;
    // Adds a character instance under its ID.
    Result<void>             insert(CharacterInstance character_instance);
    // Removes the character with the specified ID.
    Result<void>             erase(CharacterID character_id);

private:
    RosterState& m_state;
};

// Provides lookup, insertion, and extraction of items in a borrowed inventory state.
class InventoryRepository {
public:
    // Borrows the state containing the item instances.
    explicit InventoryRepository(InventoryState& inventory_state) : m_state(inventory_state) {};
    // Looks up a item by ID and returns nullptr if it is absent.
    const ItemInstance*  find(ItemID item_id) const;
    // Adds a item instance under its ID.
    Result<void>         insert(ItemInstance item_instance) const;
    // Removes the specified item and returns it to the caller.
    Result<ItemInstance> extract(ItemID item_id) const;

private:
    InventoryState& m_state;
};

// Provides lookup and mutation of teams in a borrowed team state.
class TeamRepository {
public:
    // Borrows the state containing the team instances.
    explicit TeamRepository(TeamState& team_state) : m_state(team_state) {};
    // Looks up a team by ID and returns nullptr if it is absent.
    const Team*  find(TeamID team_id) const;
    // Adds a team instance under its ID.
    Result<void> insert(Team team);
    // Replaces the existing team with the same ID.
    Result<void> replace(Team team);
    // Removes the team with the specified ID.
    Result<void> erase(TeamID item_id);

private:
    TeamState& m_state;
};

#endif //PROJECTSKYLAKE_REPOSITORIES_H
