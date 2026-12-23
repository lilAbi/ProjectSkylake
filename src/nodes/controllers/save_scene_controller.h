#pragma once

#include "game/persistence/save_types.h"
#include "util/console.hpp"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/label.hpp>

class GameRuntime;

// Shared slot picker for creating and loading profiles.
class SaveSceneController : public godot::Control {
    GDCLASS(SaveSceneController, godot::Control)
public:
    SaveSceneController() = default;
    ~SaveSceneController() override = default;
    enum class Mode { NewGame, LoadGame };

protected:
    static void _bind_methods();

private:
    inline void get_godot_objects();
    inline void bind_signals();

public:
    void _ready() override;
    // Stores a borrowed reference to the game runtime.
    void configure(GameRuntime& runtime, Mode mode);

private:
    void select_slot(std::int32_t slot);
    void refresh_slots();
    void on_slot_1_pressed();
    void on_slot_2_pressed();
    void on_slot_3_pressed();
    void on_back_button_pressed();

    godot::String slot_details(const SaveMetadata& saved);
    godot::String load_failure(const Error& error);

private:
    Logger*        m_logger = Logger::get();
    godot::Button* m_slot_1_button = nullptr;
    godot::Button* m_slot_2_button = nullptr;
    godot::Button* m_slot_3_button = nullptr;
    godot::Button* m_back_button = nullptr;
    godot::Label*  m_status_label = nullptr;
    godot::Label*  m_title_label = nullptr;
    GameRuntime*   m_runtime = nullptr;
    Mode           m_mode = Mode::LoadGame;
    bool           m_busy = false;
};
