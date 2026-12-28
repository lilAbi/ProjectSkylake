#include "debug_service.h"

#include "game/app/events.h"
#include "game/content/catalog.h"
#include "game/core/report_error.h"
#include "game/state/game_state.h"
#include "util/console.hpp"

namespace debug {

    Result<void> DebugService::edit_resource(const ResourceID& id, ResourceEdit operation, std::int64_t amount, Revision expected) {
        const auto status = this->check_revision(expected);
        if (std::holds_alternative<Error>(status))
            return status;
        if (amount < 0 || !m_context.m_content_catalog.find(id))
            return report_error(Error_code::invalid_argument, "Choose a known resource and a nonnegative amount.");

        auto&      wallet = m_context.m_game_state.m_wallet;
        const auto before = wallet.get_balance_for_resource(id);
        // Both operands are in [0, INT64_MAX]. Only subtract the smaller from the larger.
        if (operation == ResourceEdit::set) {
            operation = amount >= before ? ResourceEdit::grant : ResourceEdit::remove;
            amount = amount >= before ? amount - before : before - amount;
        }
        if (operation != ResourceEdit::grant && operation != ResourceEdit::remove)
            return report_error(Error_code::invalid_argument, "Unknown wallet operation.");
        if (amount == 0)
            return std::monostate{};

        const ResourceBundle change{{{id, amount}}};
        const auto           result = operation == ResourceEdit::grant ? wallet.grant(change) : wallet.try_spend(change);
        if (std::holds_alternative<Error>(result))
            return result;

        ++m_context.m_revision.m_value;
        // A full notification queue must never cause a successful edit to be retried.
        try {
            const auto after = wallet.get_balance_for_resource(id);
            if (m_context.m_events.post(WalletEdited{id, before, after, m_context.m_revision}) != Post_result::posted)
                Logger::get()->warn("[Debug] WalletEdited could not be queued.");
        } catch (...) {
            // Screens also track the committed revision.
        }
        return std::monostate{};
    }

    Result<void> DebugService::clear_roster(Revision expected) {
        const auto status = check_revision(expected);
        if (std::holds_alternative<Error>(status))
            return status;
        auto&       state = m_context.m_game_state;
        const auto& reserved = m_context.m_reservations;
        if (!reserved.m_battle_characters.empty() || !reserved.m_idle_characters.empty() || !state.m_idle.m_assignments.empty())
            return report_error(Error_code::busy, "Finish battles and idle assignments before clearing the roster.");
        if (state.m_roster.m_characters.empty())
            return std::monostate{};

        // Team slots reference characters. Equipment belongs to the inventory.
        // Keep team definitions, receipts and the monotonic character ID counter.
        for (auto& [id, team] : state.m_teams.m_teams)
            for (auto& member : team.m_slots)
                member.reset();
        state.m_roster.m_characters.clear();
        ++m_context.m_revision.m_value;
        (void)notify_on_roster_changed(m_context);
        return std::monostate{};
    }

    Result<void> DebugService::check_revision(Revision expected) const {
        const auto status = check_service_mutation(m_context);
        if (std::holds_alternative<Error>(status))
            return status;
        if (expected != m_context.m_revision)
            return report_error(Error_code::stale_revision, "Profile changed. Review the current values and try again.");
        return std::monostate{};
    }

}