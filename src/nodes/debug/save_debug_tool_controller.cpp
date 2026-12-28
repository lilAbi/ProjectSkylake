#include "save_debug_tool_controller.h"

#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/godot_bindings.hpp"

bool SaveDebugToolController::bind_controls() {
    // grab references to godot objects
    m_slots = {
        core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Save::Slot1Button)),
        core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Save::Slot2Button)),
        core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Save::Slot3Button))
    };
    m_save = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::SaveNow));
    m_reload = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::ReloadSlot));
    m_confirm = core::gdcast<godot::ConfirmationDialog>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::ReloadConfirmation));
    m_status = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::SaveStatus));
    godot::Button* scan = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::debug::SaveDebugToolController::RefreshSlots));
    // check for any invalid references to godot objects
    if (std::ranges::find(m_slots, nullptr) != m_slots.end() || !m_save || !m_reload || !m_confirm || !m_status || !scan)
        return false;
    core::connect_signal(scan, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveDebugToolController::refresh_slots));
    core::connect_signal(m_save, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveDebugToolController::save_now));
    core::connect_signal(m_reload, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveDebugToolController::request_reload));
    core::connect_signal(m_confirm, core::labels::signal::ConfirmationDialog::confirmed, callable_mp(this, &SaveDebugToolController::confirm_reload));
    core::connect_signal(m_confirm, core::labels::signal::ConfirmationDialog::canceled, callable_mp(this, &SaveDebugToolController::cancel_reload));
    return true;
}

void SaveDebugToolController::refresh(GameRuntime& runtime) {
    this->refresh_slots();
}

void SaveDebugToolController::on_deactivated() {
    this->cancel_reload();
    m_confirm->hide();
}

void SaveDebugToolController::refresh_slots() {
    auto* game = this->get_runtime();
    if (!game) return;
    const auto active = game->active_slot();
    debug_ui::status(*m_status, active ? "" : "Create or load a profile to enable saving and reloading.");
    m_save->set_disabled(!active);
    m_reload->set_disabled(true);
    const auto result = game->get_save_service().slots();
    if (const auto* error = std::get_if<Error>(&result)) {
        for (auto* slot : m_slots)
            slot->set_text("Unavailable");
        debug_ui::status(*m_status, debug_ui::text(error->m_message), true);
        return;
    }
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
                line += "    " + debug_ui::text(it->m_error->m_message);
        } else {
            const auto& info = *it->m_metadata;
            line += debug_ui::text(info.m_profile_id) + "      /      Floors cleared    " + godot::String::num_int64(info.m_highest_completed.m_value);
            line += "\nSaved    " + godot::Time::get_singleton()->get_datetime_string_from_unix_time(info.m_saved_at.time_since_epoch().count(), true) + " UTC";
            if (active == number)
                m_reload->set_disabled(false);
        }
        m_slots[i]->set_text(line);
    }
}

void SaveDebugToolController::save_now() {
}

void SaveDebugToolController::request_reload() {
}

void SaveDebugToolController::confirm_reload() {
}

void SaveDebugToolController::cancel_reload() {
    m_pending.reset();
}