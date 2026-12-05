#include "service_context.h"
#include "game/core/report_error.h"

#include "game/event/event_bus.h"
#include "game/state/game_state.h"

#include <limits>

Result<void> check_service_mutation(const ServiceContext& context) {
    if (!context.m_events.is_owner_thread()) {
        return report_error(Error_code::invalid_phase, "Game state must be accessed on the runtime owner thread.");
    }
    if (context.m_events.is_shutting_down() || context.m_game_state.m_profile.m_profile_id.empty()) {
        return report_error(Error_code::not_configured, "No active player profile.");
    }
    if (context.m_revision.m_value < 0 || context.m_revision.m_value == std::numeric_limits<std::int64_t>::max()) {
        return report_error(Error_code::overflow, "Invalid or exhausted game-state revision.");
    }
    return std::monostate{};
}