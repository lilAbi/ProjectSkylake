#pragma once

#include "audio_controller.h"
#include "input_controller.h"
#include "save_controller.h"
#include "scene_coordinator.h"
#include "game/app/game_runtime.h"
#include "util/console.hpp"

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

#include <memory>

// Owns the game runtime and wires it into the Godot main scene at startup.
class GameApplication : public godot::Node {
    GDCLASS(GameApplication, godot::Node)

public:
    // Uses default initialization for the game application.
    GameApplication() = default;
    // Uses default destruction for the game application.
    ~GameApplication() override = default;

protected:
    // Provides the Godot binding hook. No bindings are registered here yet.
    static void _bind_methods();

private:
    // Resolves the main scene's controllers and debug root.
    inline void get_godot_objects();
    // Provides a placeholder for connections on the main scene.
    inline void bind_signals();

public:
    // Creates and initializes the game runtime when the node enters the tree.
    void _enter_tree() override;
    // Releases the owned game runtime when leaving the tree.
    void _exit_tree() override;
    // Resolves scene dependencies, wires the coordinator, and starts the game outside the editor.
    void _ready() override;
    // process the game event bus
    void _process(double delta) override;
    //run startup processes
    // Configures debug tooling and shows the title scene.
    void start_game();

private:

    // Supplies the loaded catalog to the debug browser in debug mode.
    void configure_debug();

    //void configure__

private:
    Logger*                      m_logger = Logger::get();
    SceneCoordinator*            m_scene_coordinator = nullptr;
    SaveController*              m_save_controller = nullptr;
    AudioController*             m_audio_controller = nullptr;
    InputController*             m_input_controller = nullptr;
    godot::Node*                 m_debug_root = nullptr;
    std::unique_ptr<GameRuntime> m_runtime = nullptr;
};
