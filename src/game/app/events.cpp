#include "events.h"

bool notify_on_roster_changed(const ServiceContext& context) {
    try {
        return context.m_events.post(RosterChanged{.m_revision = context.m_revision}) == Post_result::posted;
    } catch (...) {
        return false;
    }
}