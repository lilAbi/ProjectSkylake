#include "save_scene_controller.h"

#include "game/app/game_runtime.h"

#include <array>
#include <algorithm>
#include <random>

#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/engine.hpp"
#include "util/godot_bindings.hpp"

void SaveSceneController::_bind_methods() {
    core::add_signal<SaveSceneController>(godot::MethodInfo(core::labels::signal::SaveSceneController::game_title_requested));
    core::add_signal<SaveSceneController>(godot::MethodInfo(core::labels::signal::SaveSceneController::start_game_requested));
}

void SaveSceneController::get_godot_objects() {
    m_slot_1_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Save::Slot1Button));
    m_slot_2_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Save::Slot2Button));
    m_slot_3_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Save::Slot3Button));
    m_status = core::gdcast<godot::Label>(this->get_node_or_null("%StatusLabel"));
    m_back_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Save::BackButton));
}

void SaveSceneController::bind_signals() {
    core::connect_signal(m_slot_1_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveSceneController::on_slot_1_pressed));
    core::connect_signal(m_slot_2_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveSceneController::on_slot_2_pressed));
    core::connect_signal(m_slot_3_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveSceneController::on_slot_3_pressed));
    core::connect_signal(m_back_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveSceneController::on_back_button_pressed));
}

void SaveSceneController::_ready() {
    if (core::Engine::is_editor_active()) return;
    this->get_godot_objects();
    this->bind_signals();
    refresh_slots();
}

void SaveSceneController::configure(GameRuntime& runtime, Mode mode) {
    m_runtime = &runtime;
    m_mode = mode;
}

void SaveSceneController::refresh_slots() {
    auto* title = core::gdcast<godot::Label>(get_node_or_null("%TitleLabel"));
    if (title) title->set_text(m_mode == Mode::NewGame ? "New Game" : "Load Game");

    const std::array buttons{m_slot_1_button, m_slot_2_button, m_slot_3_button};
    for (auto* button : buttons) if (button) button->set_disabled(true);
    if (!m_runtime) {
        m_logger->error("[SaveSceneController] Runtime not configured.");
        return;
    }
    const auto listed = m_runtime->get_save_service().slots();
    if (const auto* error = std::get_if<Error>(&listed)) {
        if (m_status) m_status->set_text(godot::String::utf8(error->m_message.c_str()));
        return;
    }
    const auto& slots = std::get<std::vector<SaveSlotInfo>>(listed);
    for (std::size_t index = 0; index < buttons.size(); ++index) {
        auto* button = buttons[index];
        if (!button) continue;
        const SaveSlot slot{static_cast<std::int32_t>(index + 1)};
        const auto found = std::ranges::find(slots, slot, &SaveSlotInfo::m_slot);
        const bool occupied = found != slots.end();
        const bool readable = occupied && found->m_metadata.has_value() && !found->m_error;
        std::string title_text = "Slot " + std::to_string(slot.m_value) + "\n";
        if (!occupied) title_text += "Empty";
        else if (!readable) title_text += "Unreadable";
        else title_text += "Floor " + std::to_string(found->m_metadata->m_highest_completed.m_value);
        button->set_text(godot::String::utf8(title_text.c_str()));
        button->set_disabled(m_mode == Mode::NewGame ? occupied : !readable);
    }
}

void SaveSceneController::select_slot(const std::int32_t slot) {
    if (m_busy || !m_runtime) return;
    m_busy = true;
    Result<void> result;
    if (m_mode == Mode::NewGame) {
        std::random_device entropy;
        const auto seed = (static_cast<std::uint64_t>(entropy()) << 32) ^ static_cast<std::uint64_t>(entropy());
        result = m_runtime->new_game(SaveSlot{slot}, NewGameRequest{
            .m_profile_id = "profile-" + std::to_string(seed),
            .m_display_name = "Player",
            .m_master_seed = Seed{seed},
            // Prototype starter grant, not a persistence concern.
            .m_starting_resources = ResourceBundle{{{ResourceID{"resource.summon_token"}, 20}}}
        });
    } else {
        result = m_runtime->load_profile(SaveSlot{slot});
    }
    if (const auto* error = std::get_if<Error>(&result)) {
        m_busy = false;
        if (m_status) m_status->set_text(godot::String::utf8(error->m_message.c_str()));
        refresh_slots();
        return;
    }
    emit_signal(core::labels::signal::SaveSceneController::start_game_requested);
}

void SaveSceneController::on_slot_1_pressed() {
    m_logger->debug("[SaveSceneController] {}() called", __FUNCTION__);
    this->select_slot(1);
}

void SaveSceneController::on_slot_2_pressed() {
    m_logger->debug("[SaveSceneController] {}() called", __FUNCTION__);
    this->select_slot(2);
}

void SaveSceneController::on_slot_3_pressed() {
    m_logger->debug("[SaveSceneController] {}() called", __FUNCTION__);
    this->select_slot(3);
}

void SaveSceneController::on_back_button_pressed() {
    m_logger->debug("[SaveSceneController] {}() called", __FUNCTION__);
    this->emit_signal(core::labels::signal::SaveSceneController::game_title_requested);
}