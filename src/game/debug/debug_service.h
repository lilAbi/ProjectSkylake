#ifndef PROJECTSKYLAKE_DEBUGSERVICE_H
#define PROJECTSKYLAKE_DEBUGSERVICE_H

#include "game/app/service_context.h"
#include "game/core/types.h"

#include <cstdint>

namespace debug {

    enum class ResourceEdit {
        grant,
        remove,
        set
    };

    // Delivered after a committed developer edit. Game state remains authoritative.
    struct WalletEdited {
        ResourceID   m_resource;
        std::int64_t m_before;
        std::int64_t m_after;
        Revision     m_revision;
    };

    // Owner-thread commands available only to a development build.
    class DebugService {
    public:
        explicit DebugService(ServiceContext& context) : m_context(context) {}
        // Uses the real wallet's validation, affordability and overflow checks.
        [[nodiscard]] Result<void> edit_resource(const ResourceID& id, ResourceEdit operation, std::int64_t amount, Revision expected) const;
        // Rejects stale confirmations and characters reserved by an activity.
        [[nodiscard]] Result<void> clear_roster(Revision expected);
    private:
        [[nodiscard]] Result<void> check_revision(Revision expected) const;
        ServiceContext&            m_context;
    };
}

#endif //PROJECTSKYLAKE_DEBUGSERVICE_H
