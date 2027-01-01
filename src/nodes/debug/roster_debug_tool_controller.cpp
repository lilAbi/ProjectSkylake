#include "roster_debug_tool_controller.h"

#include "debug_ui.h"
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

void RosterDebugToolController::refresh(GameRuntime& game_runtime) {
    m_list->clear();
    m_ids.clear();
    m_status->set_text("");
    int32_t selected = 0;
    if (game_runtime.has_profile()) {
        const auto roster = game_runtime.get_roster_service().get_view();
        m_ids.reserve(roster.m_characters.size());
        for (const auto& character : roster.m_characters) {
            const auto row = m_list->add_item(
                godot::String(core::utils::GodotStringConverter(fmt::format("#{}    {}    Lv. {}", character.m_id.m_value, character.m_display_name, character.m_level)))
            );
            if (m_selected == character.m_id)
                selected = row;
            m_ids.push_back(character.m_id);
        }
    }
    m_count->set_text(godot::String(core::utils::GodotStringConverter(fmt::format("Characters    {}", m_ids.size()))));
    m_clear->set_disabled(m_ids.empty());
    if (m_ids.empty()) {
        m_selected.reset();
        m_title->set_text(game_runtime.has_profile() ? "Empty roster" : "No active profile");
        m_details->set_text(game_runtime.has_profile() ? "Summon a character at the Shrine to inspect it here." : "Create or load a profile to inspect its roster.");
        return;
    }
    m_list->select(selected);
    m_list->ensure_current_is_visible();
    this->select_character(selected);
}

void RosterDebugToolController::on_deactivated() {
    this->cancel_clear();
    m_confirm->hide();
}

void RosterDebugToolController::select_character(const std::int64_t index) {
    auto* game_runtime = this->get_runtime();
    if (!game_runtime || index < 0 || static_cast<std::size_t>(index) >= m_ids.size())
        return;
    m_selected = m_ids[static_cast<std::size_t>(index)];
    const auto result = game_runtime->get_roster_service().get_detailed_character_view(*m_selected);
    if (const auto* error = std::get_if<Error>(&result)) {
        m_title->set_text("Character unavailable");
        m_details->set_text(godot::String(core::utils::GodotStringConverter(error->m_message)));
        return;
    }
    const auto& view = std::get<CharacterDetailsView>(result);
    const auto& summary = view.m_summary;
    const auto& stats = view.m_stats;
    const auto& skills = view.m_progression.m_skills;
    m_title->set_text(godot::String(core::utils::GodotStringConverter(summary.m_display_name)));
    const auto& catalog = game_runtime->get_content_catalog();
    std::string traits;
    for (const auto& id : view.m_traits) {
        const auto* trait = catalog.find(id);
        if (!traits.empty())
            traits += ", ";
        traits += trait ? trait->m_name : id.m_value;
    }
    m_details->set_text(
        godot::String(core::utils::GodotStringConverter(
            fmt::format(
                "ID    #{}      /      {}\n\nLevel    {}      /      Experience    {}\n\n"
                "Strength    {}        Agility    {}\nVitality    {}        Intelligence    {}\n"
                "Max HP    {}        Attack    {}\nDefense    {}        Speed    {}\n\n"
                "Traits    {}\n\nUnlocked skills    {} / {}\nAvailable skill points    {}\nEquipped items    {}",
                summary.m_id.m_value,
                summary.m_class_id.m_value,
                summary.m_level,
                view.m_progression.m_experience,
                stats.get(Stat_type::strength),
                stats.get(Stat_type::agility),
                stats.get(Stat_type::vitality),
                stats.get(Stat_type::intelligence),
                stats.get(Stat_type::max_hp),
                stats.get(Stat_type::attack),
                stats.get(Stat_type::defense),
                stats.get(Stat_type::speed),
                traits.empty() ? "None" : traits,
                skills.m_unlocked.size(),
                view.m_tree.m_nodes.size(),
                skills.m_available_points,
                view.m_equipment.m_slots.size()
            )
        ))
    );
}

void RosterDebugToolController::request_clear() {
    auto* game_runtime = this->get_runtime();
    if (!game_runtime || !game_runtime->has_profile() || m_ids.empty() || m_pending)
        return;
    if (game_runtime->get_revision() != this->get_displayed_revision()) {
        this->refresh_if_changed();
        debug_ui::status(*m_status, "Roster changed. Review the updated list first.", true);
        return;
    }
    m_pending = this->get_displayed_revision();
    m_confirm->set_text(
        godot::String(core::utils::GodotStringConverter(
            fmt::format(
                "Remove {} {} from slot {} and empty all team slots?\n"
                "Inventory and team names are kept. The next save or normal exit will persist this change.",
                m_ids.size(),
                m_ids.size() == 1 ? "character" : "characters",
                game_runtime->get_active_slot()->m_value
            )
        ))
    );
    m_confirm->popup_centered();
    m_confirm->get_cancel_button()->grab_focus();
}

void RosterDebugToolController::confirm_clear() {
    auto* game_runtime = this->get_runtime();
    if (!game_runtime || !m_pending)
        return;
    const auto expected = *m_pending;
    m_pending.reset();
    const auto result = game_runtime->get_debug_service().clear_roster(expected);
    this->refresh_if_changed();
    if (const auto* error = std::get_if<Error>(&result))
        debug_ui::status(*m_status, godot::String(core::utils::GodotStringConverter(error->m_message)), true);
    else
        debug_ui::status(*m_status, "Roster cleared in memory. Reload restores the entire last save.");
}

void RosterDebugToolController::cancel_clear() {
    m_pending.reset();
}