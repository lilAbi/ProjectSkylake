#include "save_scene_controller.h"

#include "game/app/game_runtime.h"

#include <array>
#include <algorithm>
#include <random>

#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/engine.hpp"
#include "util/godot_bindings.hpp"

#include <godot_cpp/classes/texture_rect.hpp>

void SaveSceneController::_bind_methods() {
    core::add_signal<SaveSceneController>(godot::MethodInfo(core::labels::signal::SaveSceneController::game_title_requested));
    core::add_signal<SaveSceneController>(godot::MethodInfo(core::labels::signal::SaveSceneController::start_game_requested));
}

void SaveSceneController::get_godot_objects() {
    m_slot_1_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Save::Slot1Button));
    m_slot_2_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Save::Slot2Button));
    m_slot_3_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Save::Slot3Button));
    m_back_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Save::BackButton));
    m_status_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Save::StatusLabel));
    m_title_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Save::TitleLabel));
}

void SaveSceneController::bind_signals() {
    core::connect_signal(m_slot_1_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveSceneController::on_slot_1_pressed));
    core::connect_signal(m_slot_2_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveSceneController::on_slot_2_pressed));
    core::connect_signal(m_slot_3_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveSceneController::on_slot_3_pressed));
    core::connect_signal(m_back_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &SaveSceneController::on_back_button_pressed));
}

void SaveSceneController::_ready() {
    if (core::Engine::is_editor_active())
        return;
    this->get_godot_objects();
    this->bind_signals();
    refresh_slots();
}

void SaveSceneController::configure(GameRuntime& runtime, Mode mode) {
    m_runtime = &runtime;
    m_mode = mode;
}

void SaveSceneController::refresh_slots() {
    // set title based on save mode
    if (m_title_label) m_title_label->set_text(m_mode == Mode::NewGame ? "New Game" : "Load Game");
    const std::array buttons{m_slot_1_button, m_slot_2_button, m_slot_3_button};
    //disable all buttons
    for (auto* button : buttons)
        if (button) button->set_disabled(true);
    //validate if game runtime exist
    if (!m_runtime) {
        m_logger->error("[SaveSceneController] Runtime not configured.");
        return;
    }
    const auto save_slots_result = m_runtime->get_save_service().slots();
    if (const auto* error = std::get_if<Error>(&save_slots_result)) {
        if (m_status_label) m_status_label->set_text(godot::String::utf8(error->m_message.c_str()));
        return;
    }
    godot::Button* first_available = nullptr;
    const auto&    save_slots = std::get<std::vector<SaveSlotInfo>>(save_slots_result);
    for (std::size_t index = 0; index < buttons.size(); ++index) {
        auto* button = buttons[index];
        if (!button) continue;
        const SaveSlot slot{static_cast<std::int32_t>(index + 1)};
        const auto     found = std::ranges::find(save_slots, slot, &SaveSlotInfo::m_slot);
        const bool     is_occupied = found != save_slots.end();
        const bool     is_readable = is_occupied && found->m_metadata.has_value() && !found->m_error;
        const bool     is_disabled = m_mode == Mode::NewGame ? is_occupied : !is_readable;
        godot::String  summary = "Empty";
        if (is_readable) {
            const auto cleared = found->m_metadata->m_highest_completed.m_value;
            summary = cleared == 0 ? godot::String("No floors cleared") : "Floor " + godot::String::num_int64(cleared) + " cleared";
        } else if (is_occupied) {
            summary = "Unreadable";
        }
        // The controls belong to this slot, so each lookup is relative to its button.
        if (auto* label = core::gdcast<godot::Label>(button->get_node_or_null(core::labels::node::Save::Summary))) {
            label->set_text(summary);
        }
        if (auto* landscape = core::gdcast<godot::TextureRect>(button->get_node_or_null(core::labels::node::Save::Landscape))) {
            landscape->set_visible(is_readable);
        }
        if (auto* crest = core::gdcast<godot::TextureRect>(button->get_node_or_null(core::labels::node::Save::Empty))) {
            crest->set_visible(!is_readable);
        }
        button->set_accessibility_name(button->get_text() + ", " + summary);
        button->set_disabled(is_disabled);
        button->set_modulate(is_disabled ? godot::Color(0.65f, 0.74f, 0.74f) : godot::Color(1, 1, 1));
        if (!is_disabled && !first_available) first_available = button;
    }
    if (first_available) first_available->grab_focus();
    else {
        if (m_status_label && m_status_label->get_text().is_empty()) {
            m_status_label->set_text(m_mode == Mode::NewGame ? "No empty save slots." : "No readable saves yet.");
        }
        if (m_back_button)
            m_back_button->grab_focus();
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
        if (m_status_label) m_status_label->set_text(godot::String::utf8(error->m_message.c_str()));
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