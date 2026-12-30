#include "save_debug_tool_controller.h"

#include "debug_ui.h"

#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/engine.hpp"
#include "util/godot_bindings.hpp"

#include "godot_cpp/classes/time.hpp"

void SaveDebugToolController::get_godot_objects() {
    m_slots = {
        core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Save::Slot1Button)),
        core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Save::Slot2Button)),
        core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Save::Slot3Button))
    };
    m_save = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::SaveNow));
    m_reload = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::ReloadSlot));
    m_confirm = core::gdcast<godot::ConfirmationDialog>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::ReloadConfirmation));
    m_status = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::SaveStatus));
    m_scan = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::RefreshSlots));
}

void SaveDebugToolController::bind_signals() {
    core::connect_signal(m_scan, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveDebugToolController::refresh_slots));
    core::connect_signal(m_save, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveDebugToolController::save_now));
    core::connect_signal(m_reload, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveDebugToolController::request_reload));
    core::connect_signal(m_confirm, core::labels::signal::ConfirmationDialog::confirmed, callable_mp(this, &SaveDebugToolController::confirm_reload));
    core::connect_signal(m_confirm, core::labels::signal::ConfirmationDialog::canceled, callable_mp(this, &SaveDebugToolController::cancel_reload));
}

void SaveDebugToolController::_ready() {
    if (core::Engine::is_editor_active())
        return;
    this->get_godot_objects();
    this->bind_signals();
}

void SaveDebugToolController::refresh(GameRuntime&) {
    this->refresh_slots();
}

void SaveDebugToolController::refresh_slots() {
    // Get game runtime
    auto* game = this->get_runtime();
    if (!game) return;
    const auto active = game->get_active_slot();
    debug_ui::status(*m_status, active ? "" : "Create or load a profile to enable saving and reloading.");
    m_save->set_disabled(!active);
    m_reload->set_disabled(true);
    // Grab all current save slots and mark them inactive
    const auto result = game->get_save_service().slots();
    if (const auto* error = std::get_if<Error>(&result)) {
        for (auto* slot : m_slots)
            slot->set_text("Unavailable");
        debug_ui::status(*m_status, godot::String(core::utils::GodotStringConverter(error->m_message)), true);
        return;
    }
    // Enable save slots if they are valid and correctly configured
    const auto& slots = std::get<std::vector<SaveSlotInfo>>(result);
    for (std::size_t i = 0; i < m_slots.size(); ++i) {
        const SaveSlot number{static_cast<std::int32_t>(i + 1)};
        const auto     it = std::ranges::find(slots, number, &SaveSlotInfo::m_slot);
        godot::String  line = active == number ? "ACTIVE      " : "";
        if (it == slots.end()) {
            line += "Empty";
        } else if (!it->m_metadata || it->m_error) {
            line += "Unreadable";
            if (it->m_error)
                line += "    " + godot::String(core::utils::GodotStringConverter(it->m_error->m_message));
        } else {
            const auto& info = *it->m_metadata;
            line += godot::String(core::utils::GodotStringConverter(info.m_profile_id)) + "      /      Floors cleared    " + godot::String::num_int64(info.m_highest_completed.m_value);
            line += "\nSaved    " + godot::Time::get_singleton()->get_datetime_string_from_unix_time(info.m_saved_at.time_since_epoch().count(), true) + " UTC";
            if (active == number)
                m_reload->set_disabled(false);
        }
        m_slots[i]->set_text(line);
    }
}

void SaveDebugToolController::save_now() {
    // Get game runtime
    auto* game = this->get_runtime();
    if (!game || !game->has_profile())
        return;
    if (this->get_displayed_revision() != game->get_revision()) {
        this->refresh_if_changed();
        debug_ui::status(*m_status, "Profile changed. Review the current slot before saving.", true);
        return;
    }
    const auto result = game->save_profile();
    if (const auto* error = std::get_if<Error>(&result)) {
        debug_ui::status(*m_status, godot::String(core::utils::GodotStringConverter(error->m_message)), true);
        return;
    }
    refresh_slots();
    if (m_status->get_text().is_empty())
        debug_ui::status(*m_status, "Saved the active profile.");
}

void SaveDebugToolController::request_reload() {
    // Get game runtime
    const auto* game = this->get_runtime();
    if (!game || !game->has_profile() || m_pending)
        return;
    if (this->get_displayed_revision() != game->get_revision()) {
        this->refresh_if_changed();
        debug_ui::status(*m_status, "The profile changed. Review it before reloading.", true);
        return;
    }
    m_pending = this->get_displayed_revision();
    m_confirm->set_text("Reload slot " + godot::String::num_int64(game->get_active_slot()->m_value) + " from disk? All unsaved changes will be lost.");
    m_confirm->popup_centered();
    m_confirm->get_cancel_button()->grab_focus();
}

void SaveDebugToolController::confirm_reload() {
    auto* game = this->get_runtime();
    if (!game || !m_pending)
        return;
    const auto expected = *m_pending;
    m_pending.reset();
    const auto slot = game->get_active_slot();
    if (!slot || game->get_revision() != expected) {
        this->refresh_if_changed();
        debug_ui::status(*m_status, "Profile changed. Reload canceled.", true);
        return;
    }
    const auto result = game->load_profile(*slot);
    this->refresh_if_changed();
    if (const auto* error = std::get_if<Error>(&result))
        debug_ui::status(*m_status, debug_ui::text(error->m_message), true);
    else
        debug_ui::status(*m_status, "Reloaded the active profile from disk.");
}

void SaveDebugToolController::cancel_reload() {
    m_pending.reset();
}

void SaveDebugToolController::on_deactivated() {
    cancel_reload();
    m_confirm->hide();
}