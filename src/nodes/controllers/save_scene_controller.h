#pragma once

#include "util/console.hpp"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/label.hpp>

class GameRuntime;

// Handles save-slot selection and navigation from the load-game screen.
class SaveSceneController : public godot::Control {
    GDCLASS(SaveSceneController, godot::Control)
public:
    // Uses default initialization for the save scene controller.
    SaveSceneController() = default;
    // Uses default destruction for the save scene controller.
    ~SaveSceneController() override = default;

protected:
    // Registers the return-to-title and start-game signals.
    static void _bind_methods();

private:
    // Resolves the scene's button nodes for signal wiring.
    inline void get_godot_objects();
    // Connects the scene's buttons to their C++ handlers.
    inline void bind_signals();

public:
    // Resolves scene nodes and connects signals when the scene is ready at runtime.
    void _ready() override;
    // Stores a borrowed reference to the game runtime.
    void configure(GameRuntime& runtime);

private:
    // Emits the start-game signal for the selected slot while profile loading is pending.
    void load_slot(std::int32_t slot);
    // Passes slot 1 to the slot-selection handler.
    void on_slot_1_pressed();
    // Passes slot 2 to the slot-selection handler.
    void on_slot_2_pressed();
    // Passes slot 3 to the slot-selection handler.
    void on_slot_3_pressed();
    // Emits the request to return to the title screen.
    void on_back_button_pressed();

private:
    Logger*        m_logger = Logger::get();
    godot::Button* m_slot_1_button = nullptr;
    godot::Button* m_slot_2_button = nullptr;
    godot::Button* m_slot_3_button = nullptr;
    godot::Button* m_back_button = nullptr;
    godot::Label* m_status = nullptr;
    GameRuntime* m_runtime = nullptr;
};
