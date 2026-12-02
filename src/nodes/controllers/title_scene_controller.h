#pragma once

#include "util/console.hpp"

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/core/class_db.hpp>

// Connects title-screen actions to navigation requests and pending settings and quit handlers.
class TitleSceneController : public godot::Control {
    GDCLASS(TitleSceneController, godot::Control)
public:
    // Uses default initialization for the title scene controller.
    TitleSceneController() = default;
    // Uses default destruction for the title scene controller.
    ~TitleSceneController() override = default;

protected:
    // Registers the new-game and load-game request signals.
    static void _bind_methods();

private:
    // Resolves the scene's button nodes for signal wiring.
    inline void get_godot_objects();
    // Connects the scene's buttons to their C++ handlers.
    inline void bind_signals();

public:
    // Resolves scene nodes and connects signals when the scene is ready at runtime.
    void _ready() override;

private:
    // Emits the new-game request.
    void on_new_game_button_pressed();
    // Emits the request to open the load-game screen.
    void on_load_game_button_pressed();
    // Logs use of the settings button while the settings screen is pending.
    void on_settings_button_pressed();
    // Logs use of the quit button while quit handling is pending.
    void on_quit_button_pressed();

private:
    Logger*        m_logger = Logger::get();
    godot::Button* m_new_game_button = nullptr;
    godot::Button* m_load_game_button = nullptr;
    godot::Button* m_settings_button = nullptr;
    godot::Button* m_quit_button = nullptr;
};
