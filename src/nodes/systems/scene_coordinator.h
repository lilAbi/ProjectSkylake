#pragma once

#include "util/console.hpp"

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

class GameRuntime;

// Mounts screens and activity scenes under their Godot roots and handles navigation.
class SceneCoordinator : public godot::Node {
    GDCLASS(SceneCoordinator, godot::Node)
public:
    // Uses default initialization for the scene coordinator.
    SceneCoordinator() = default;
    // Uses default destruction for the scene coordinator.
    ~SceneCoordinator() override = default;

protected:
    // Provides the Godot binding hook. No bindings are registered here yet.
    static void _bind_methods();

private:
    // Resolves the screen, activity, and debug roots in the main scene.
    inline void get_godot_objects();
    // Provides a placeholder for connections on the main scene.
    inline void bind_signals();

public:
    // Resolves scene nodes and connects signals when the scene is ready at runtime.
    void _ready() override;

public:
    // Stores a borrowed runtime pointer for scene navigation.
    void configure(GameRuntime& runtime);

    // Replaces the current screen with the title scene and wires its navigation signals.
    void display_title_scene();

private:
    // Creates a new seeded profile and navigates to camp on success.
    void start_new_game();
    // Replaces the current screen with the camp scene and wires its shrine request.
    void display_camp_scene();
    // Reserves the battle navigation hook. Currently logs the request.
    void display_battle_scene();
    // Replaces the current screen with the shrine scene and wires the return to camp.
    void display_shrine_scene();
    // Reserves the new-game screen hook. Currently logs the request.
    void display_new_game_scene();
    // Replaces the current screen with the save-slot scene and wires its navigation signals.
    void display_load_game_scene();
    //attach nodes related to debug tooling
    // Instantiates and attaches the content catalog browser under the debug root.
    void attach_debug_tools();
    //helper functions to mount child nodes to root
    // Attaches an unparented screen node under the screen root and tracks it as current.
    void mount_scene(godot::Node* root);
    // Attaches an unparented activity node under the activity root and tracks it as current.
    void mount_activity(godot::Node* root);
    //helper functions to clear child nodes from root
    // Detaches and queues the current screen for deletion.
    void clear_scene();
    // Detaches and queues the current activity for deletion.
    void clear_activity();

private:
    Logger*      m_logger = Logger::get();
    GameRuntime* m_runtime = nullptr;
    godot::Node* m_screen_root = nullptr;
    godot::Node* m_activity_root = nullptr;
    godot::Node* m_current_scene = nullptr;
    godot::Node* m_current_activity = nullptr;
    godot::Node* m_debug_root = nullptr;
    bool         m_is_transitioning = false;
};
