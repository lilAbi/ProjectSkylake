#pragma once

#include "game/state/game_state.h"
#include "util/console.hpp"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/core/class_db.hpp>

// Connects the camp screen's buttons to navigation and pending camp actions.
class CampUISceneController : public godot::Control {
    GDCLASS(CampUISceneController, godot::Control)
public:
    CampUISceneController() = default;
    ~CampUISceneController() override = default;

protected:
    static void _bind_methods();

private:
    inline void get_godot_objects();
    inline void bind_signals();

public:
    void _ready() override;

public:
    // Copies the current wallet and floor into the freshly instantiated scene.
    void configure(const GameState& state);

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
    // Advance to the "summoning" feature
    void on_shrine_button_pressed();

private:
    Logger*        m_logger = Logger::get();
    godot::Button* m_barracks_button = nullptr;
    godot::Button* m_war_table_button = nullptr;
    godot::Button* m_forge_button = nullptr;
    godot::Button* m_campfire_button = nullptr;
    godot::Button* m_adventure_button = nullptr;
    godot::Button* m_shrine_button = nullptr;
    godot::Label*  m_points_display = nullptr;
    godot::Label*  m_summon_currency_display = nullptr;
    godot::Label*  m_floor_progress_display = nullptr;
};
