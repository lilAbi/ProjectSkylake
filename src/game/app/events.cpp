#include "events.h"
#include "util/console.hpp"

bool notify_on_roster_changed(const ServiceContext& context) {
    try {
        if (context.m_events.post(RosterChanged{.m_revision = context.m_revision}) == Post_result::posted) {
            return true;
        }
    } catch (...) {
        // A notification failure cannot roll back an already committed mutation.
    }
    try {
        Logger::get()->warn("[EventBus] RosterChanged notification could not be queued.");
    } catch (...) {}
    return false;
}
