#pragma once

#include "util/console.hpp"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/core/class_db.hpp>

// Connects the camp screen's buttons to navigation and pending camp actions.
class CampUISceneController : public godot::Control {
    GDCLASS(CampUISceneController, godot::Control)
public:
    // Uses default initialization for the camp ui scene controller.
    CampUISceneController() = default;
    // Uses default destruction for the camp ui scene controller.
    ~CampUISceneController() override = default;

protected:
    // Registers the shrine navigation signal with Godot.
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
    // Logs the barracks button press while the action is pending.
    void on_barracks_button_pressed();
    // Logs the war table button press while the action is pending.
    void on_war_table_button_pressed();
    // Logs the forge button press while the action is pending.
    void on_forge_button_pressed();
    // Logs the campfire button press while the action is pending.
    void on_campfire_button_pressed();
    // Logs the adventure button press while the action is pending.
    void on_adventure_button_pressed();
    // Emits the request to open the shrine scene.
    void on_shrine_button_pressed();

private:
    Logger*        m_logger = Logger::get();
    godot::Button* m_barracks_button = nullptr;
    godot::Button* m_war_table_button = nullptr;
    godot::Button* m_forge_button = nullptr;
    godot::Button* m_campfire_button = nullptr;
    godot::Button* m_adventure_button = nullptr;
    godot::Button* m_shrine_button = nullptr;
};
