#ifndef PROJECTSKYLAKE_REWARDS_H
#define PROJECTSKYLAKE_REWARDS_H
#include "resources.h"
#include "game/core/ids.h"
#include "game/items/item.h"

#include <vector>

// Records rewards granted for an activity and the associated receipt identity.
struct RewardReceipt {
    ReceiptID                           m_id;
    BattleID                            m_battle;
    ResourceBundle                      m_resources;
    std::map<CharacterID, std::int64_t> m_experience;
    std::vector<ItemID>                 m_items;
};

// Groups resources, character experience, and generated items awarded together.
struct RewardBundle {
    ResourceBundle                      m_resources;
    std::map<CharacterID, std::int64_t> m_experience;
    std::vector<GeneratedItem>          m_items;
};

#endif //PROJECTSKYLAKE_REWARDS_H
