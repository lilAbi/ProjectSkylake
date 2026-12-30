#include "roster_debug_tool_controller.h"

#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/engine.hpp"
#include "util/godot_bindings.hpp"

void RosterDebugToolController::get_godot_objects() {
    m_list = core::gdcast<godot::ItemList>(this->get_node_or_null(core::labels::node::debug::RosterDebugToolController::CharacterList));
    m_count = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::debug::RosterDebugToolController::RosterCount));
    m_title = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::debug::RosterDebugToolController::CharacterTitle));
    m_details = core::gdcast<godot::RichTextLabel>(this->get_node_or_null(core::labels::node::debug::RosterDebugToolController::CharacterDetails));
    m_clear = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::debug::RosterDebugToolController::ClearRoster));
    m_confirm = core::gdcast<godot::ConfirmationDialog>(this->get_node_or_null(core::labels::node::debug::RosterDebugToolController::ClearRosterConfirmation));
    m_status = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::debug::RosterDebugToolController::RosterStatus));
}

void RosterDebugToolController::bind_signals() {
    core::connect_signal(m_list, core::labels::signal::ItemList::item_selected, callable_mp(this, &RosterDebugToolController::select_character));
    core::connect_signal(m_clear, core::labels::signal::BaseButton::pressed, callable_mp(this, &RosterDebugToolController::request_clear));
    core::connect_signal(m_confirm, core::labels::signal::ConfirmationDialog::confirmed, callable_mp(this, &RosterDebugToolController::confirm_clear));
    core::connect_signal(m_confirm, core::labels::signal::ConfirmationDialog::canceled, callable_mp(this, &RosterDebugToolController::cancel_clear));
}

void RosterDebugToolController::_ready() {
    if (core::Engine::is_editor_active())
        return;
    this->get_godot_objects();
    this->bind_signals();
}

void RosterDebugToolController::refresh(GameRuntime& runtime) {
    m_list->clear();
    m_ids.clear();
    m_status->set_text("");
    int32_t selected = 0;
    if (game.has_profile()) {
        const auto roster = game.get_roster_service().get_view();
        m_ids.reserve(roster.m_characters.size());
        for (const auto& character : roster.m_characters) {
            const auto row = m_list->add_item(debug_ui::text(fmt::format("#{}    {}    Lv. {}", character.m_id.m_value, character.m_display_name, character.m_level)));
            if (m_selected == character.m_id)
                selected = row;
            m_ids.push_back(character.m_id);
        }
    }
    m_count->set_text(debug_ui::text(fmt::format("Characters    {}", m_ids.size())));
    m_clear->set_disabled(m_ids.empty());
    if (m_ids.empty()) {
        m_selected.reset();
        m_title->set_text(game.has_profile() ? "Empty roster" : "No active profile");
        m_details->set_text(game.has_profile() ? "Summon a character at the Shrine to inspect it here." : "Create or load a profile to inspect its roster.");
        return;
    }
    m_list->select(selected);
    m_list->ensure_current_is_visible();
    select_character(selected);
}

void RosterDebugToolController::on_deactivated() {
}

void RosterDebugToolController::select_character(std::int64_t index) {
}

void RosterDebugToolController::request_clear() {
}

void RosterDebugToolController::confirm_clear() {
}

void RosterDebugToolController::cancel_clear() {
}