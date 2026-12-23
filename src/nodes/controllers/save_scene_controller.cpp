#include "save_scene_controller.h"

#include "game/app/game_runtime.h"
#include "godot_cpp/classes/time.hpp"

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
    this->refresh_slots();
}

void SaveSceneController::configure(GameRuntime& runtime, const Mode mode) {
    m_runtime = &runtime;
    m_mode = mode;
}

void SaveSceneController::refresh_slots() {
    if (m_title_label)
        m_title_label->set_text(m_mode == Mode::NewGame ? "New Game" : "Load Game");
    const std::array buttons{m_slot_1_button, m_slot_2_button, m_slot_3_button};
    // A failed listing must never make an occupied slot available for creation.
    for (auto* button : buttons)
        if (button)
            button->set_disabled(true);
    if (!m_runtime) {
        m_logger->error("[SaveSceneController] Runtime not configured.");
        if (m_status_label)
            m_status_label->set_text("Save system unavailable.");
        if (m_back_button)
            m_back_button->grab_focus();
        return;
    }
    const auto save_slots_result = m_runtime->get_save_service().slots();
    if (const auto* error = std::get_if<Error>(&save_slots_result)) {
        if (m_status_label)
            m_status_label->set_text("Could not list saves. " + godot::String::utf8(error->m_message.c_str()));
        if (m_back_button)
            m_back_button->grab_focus();
        return;
    }
    godot::Button* first_available = nullptr;
    bool           has_readable_save = false;
    const auto&    save_slots = std::get<std::vector<SaveSlotInfo>>(save_slots_result);
    for (std::size_t index = 0; index < buttons.size(); ++index) {
        auto* button = buttons[index];
        if (!button)
            continue;
        const SaveSlot slot{static_cast<std::int32_t>(index + 1)};
        const auto     found = std::ranges::find(save_slots, slot, &SaveSlotInfo::m_slot);
        const bool     is_occupied = found != save_slots.end();
        const bool     is_readable = is_occupied && found->m_metadata.has_value() && !found->m_error;
        const bool     is_disabled = m_mode == Mode::NewGame ? is_occupied : !is_readable;
        godot::String  summary = "Empty";
        godot::String  details;
        if (is_readable) {
            has_readable_save = true;
            const auto cleared = found->m_metadata->m_highest_completed.m_value;
            summary = cleared == 0 ? godot::String("No floors cleared") : "Floor " + godot::String::num_int64(cleared) + " cleared";
            details = slot_details(*found->m_metadata);
        } else if (is_occupied) {
            const bool incompatible = found->m_error && found->m_error->m_code == Error_code::unsupported_version;
            summary = incompatible ? "Incompatible" : "Unreadable";
            details = incompatible ? "Different game version" : "Check the save file";
        }
        // The controls belong to this slot, so each lookup is relative to its button.
        if (auto* label = core::gdcast<godot::Label>(button->get_node_or_null(core::labels::node::Save::Summary))) {
            label->set_text(summary);
        }
        if (auto* label = core::gdcast<godot::Label>(button->get_node_or_null(core::labels::node::Save::Details))) {
            label->set_text(details);
        }
        if (auto* landscape = core::gdcast<godot::TextureRect>(button->get_node_or_null(core::labels::node::Save::Landscape))) {
            landscape->set_visible(is_readable);
        }
        if (auto* crest = core::gdcast<godot::TextureRect>(button->get_node_or_null(core::labels::node::Save::Empty))) {
            crest->set_visible(!is_readable);
        }
        auto description = button->get_text() + ", " + summary;
        if (!details.is_empty())
            description += ", " + details.replace("\n", ", ");
        button->set_accessibility_name(description);
        button->set_disabled(is_disabled);
        button->set_modulate(is_disabled ? godot::Color(0.65f, 0.74f, 0.74f) : godot::Color(1, 1, 1));
        if (!is_disabled && !first_available)
            first_available = button;
    }
    if (first_available)
        first_available->grab_focus();
    else {
        if (m_status_label && m_status_label->get_text().is_empty()) {
            if (m_mode == Mode::LoadGame) {
                m_status_label->set_text("No compatible saves available.");
            } else {
                m_status_label->set_text(
                    has_readable_save ? "All slots are occupied. Go back and choose Load to resume a game." : "All slots are occupied. Check your save files before starting a new game."
                );
            }
        }
        if (m_back_button)
            m_back_button->grab_focus();
    }
}

void SaveSceneController::select_slot(const std::int32_t slot) {
    if (m_busy || !m_runtime)
        return;
    m_busy = true;
    Result<void> result;
    if (m_mode == Mode::NewGame) {
        std::random_device entropy;
        const auto         seed = (static_cast<std::uint64_t>(entropy()) << 32) ^ static_cast<std::uint64_t>(entropy());
        result = m_runtime->new_game(
            SaveSlot{slot},
            NewGameRequest{
                .m_profile_id = "profile-" + std::to_string(seed),
                .m_display_name = "Player",
                .m_master_seed = Seed{seed},
                .m_starting_resources = ResourceBundle{{{ResourceID{"resource.summon_token"}, 20}}}
            }
        );
    } else {
        result = m_runtime->load_profile(SaveSlot{slot});
    }
    if (const auto* error = std::get_if<Error>(&result)) {
        m_busy = false;
        if (m_status_label) {
            const auto number = godot::String::num_int64(slot);
            m_status_label->set_text(
                m_mode == Mode::NewGame ? "Could not create slot " + number + ". " + godot::String::utf8(error->m_message.c_str()) : "Could not load slot " + number + ". " + load_failure(*error)
            );
        }
        this->refresh_slots();
        return;
    }
    this->emit_signal(core::labels::signal::SaveSceneController::start_game_requested);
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
godot::String SaveSceneController::slot_details(const SaveMetadata& saved) {
    auto roster = godot::String::num_int64(static_cast<std::int64_t>(saved.m_roster_size));
    roster += saved.m_roster_size == 1 ? " character" : " characters";

    // The timestamp comes from a file. Limit formatting to four-digit years.
    using namespace std::chrono;
    constexpr sys_seconds end = sys_days{year{10000} / January / 1};
    if (saved.m_saved_at < sys_seconds{} || saved.m_saved_at >= end)
        return roster;
    const auto seconds = saved.m_saved_at.time_since_epoch().count();
    const auto utc = godot::Time::get_singleton()->get_datetime_string_from_unix_time(seconds, true);
    return roster + "\n" + utc.left(16) + " UTC";
}

godot::String SaveSceneController::load_failure(const Error& error) {
    switch (error.m_code) {
    case Error_code::not_found:
        return "The save file is missing.";
    case Error_code::unsupported_version:
        return "This save requires a different game version.";
    case Error_code::corrupt_save:
        return "The save data is invalid. Check the file or restore a backup.";
    case Error_code::io_failure:
        return "Check that the save file is accessible.";
    default:
        return godot::String::utf8(error.m_message.c_str());
    }
}