#ifndef PROJECTSKYLAKE_GAME_EVENTS_H
#define PROJECTSKYLAKE_GAME_EVENTS_H

#include "service_context.h"
#include "game/core/types.h"
#include "game/economy/resources.h"
#include "game/event/event_bus.h"

#include <vector>

// Signals that a new roster revision is available.
struct RosterChanged {
    Revision m_revision;
};

// Identifies characters added by a successful summon.
struct CharactersSummoned {
    BannerID                 m_banner;
    std::vector<CharacterID> m_characters;
    ResourceCost             m_spent;
    Revision                 m_revision;
};

//notify that the roster has been changed
[[nodiscard]] bool notify_on_roster_changed(const ServiceContext& context);

#endif //PROJECTSKYLAKE_EVENTS_H
