#include "debug_service.h"

#include "game/app/events.h"
#include "game/content/catalog.h"
#include "game/core/report_error.h"
#include "game/state/game_state.h"
#include "util/console.hpp"

#include <ranges>

namespace debug {

    Result<void> DebugService::edit_resource(const ResourceID& id, ResourceEdit operation, std::int64_t amount, const Revision expected) const {
        // Validate if revision matches
        if (const auto status = this->check_revision(expected); std::holds_alternative<Error>(status))
            return status;
        // Validate if resource_id is even valid or amount is invalid
        if (amount < 0 || !m_context.m_content_catalog.find(id))
            return report_error(Error_code::invalid_argument, "Choose a known resource and a nonnegative amount.");
        // Grab current wallet state and before amount
        auto&      player_wallet = m_context.m_game_state.m_wallet;
        const auto current_balance = player_wallet.get_balance_for_resource(id);
        // Calculate the amount to add or remove from balance
        if (operation == ResourceEdit::set) {
            operation = amount >= current_balance ? ResourceEdit::grant : ResourceEdit::remove;
            amount = amount >= current_balance ? amount - current_balance : current_balance - amount;
        }
        // Validate for a valid operation
        if (operation != ResourceEdit::grant && operation != ResourceEdit::remove)
            return report_error(Error_code::invalid_argument, "Unknown wallet operation.");
        // Validate incoming new_balance is non-zero
        if (amount == 0)
            return std::monostate{};
        // Perform operation
        const ResourceBundle change{{{id, amount}}};
        const auto           result = operation == ResourceEdit::grant ? player_wallet.grant(change) : player_wallet.try_spend(change);
        if (std::holds_alternative<Error>(result))
            return result;
        ++m_context.m_revision.m_value;
        // A full notification queue must never cause a successful edit to be retried.
        try {
            WalletEdited new_wallet{
                .m_resource = id,
                .m_before = current_balance,
                .m_after = player_wallet.get_balance_for_resource(id),
                .m_revision = m_context.m_revision
            };
            if (m_context.m_events.post(new_wallet) != Post_result::posted)
                Logger::get()->warn("[Debug] A WalletEdited object could not be queued.");
        } catch (...) {
        }
        return std::monostate{};
    }

    Result<void> DebugService::clear_roster(const Revision expected) {
        // Validate if revision matches
        if (const auto status = check_revision(expected); std::holds_alternative<Error>(status))
            return status;
        // Grab current game state
        auto&       state = m_context.m_game_state;
        const auto& [battle_characters, idle_characters] = m_context.m_reservations;
        // Validate no ongoing battles are taking place
        if (!battle_characters.empty() || !idle_characters.empty() || !state.m_idle.m_assignments.empty())
            return report_error(Error_code::busy, "Finish battles and idle assignments before clearing the roster.");
        // Return if roster is currently empty
        if (state.m_roster.m_characters.empty())
            return std::monostate{};
        // Remove member references from team slots
        for (auto& team : state.m_teams.m_teams | std::views::values)
            for (auto& member : team.m_slots)
                member.reset();
        // Clear player roster
        state.m_roster.m_characters.clear();
        // Update revision and fire event
        ++m_context.m_revision.m_value;
        (void)notify_on_roster_changed(m_context);
        return std::monostate{};
    }

    Result<void> DebugService::check_revision(const Revision expected) const {
        if (const auto status = check_service_mutation(m_context); std::holds_alternative<Error>(status))
            return status;
        if (expected != m_context.m_revision)
            return report_error(Error_code::stale_revision, "Profile changed. Review the current values and try again.");
        return std::monostate{};
    }

}