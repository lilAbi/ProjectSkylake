#pragma once

#include "util/console.hpp"

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

class GameRuntime;

// Mounts screens and activity scenes under their Godot roots and handles navigation.
class SceneCoordinator : public godot::Node {
    GDCLASS(SceneCoordinator, godot::Node)
public:
    SceneCoordinator() = default;
    ~SceneCoordinator() override = default;

protected:
    static void _bind_methods();

private:
    inline void get_godot_objects();
    inline void bind_signals();

public:
    void _ready() override;

public:
    // Stores a borrowed runtime pointer for scene navigation.
    void configure(GameRuntime& runtime);

    void display_title_scene();

private:
    void display_camp_scene();
    // Reserves the battle navigation hook. Currently logs the request.
    void display_battle_scene();
    void display_shrine_scene();
    // The two routes share the same slot picker.
    void display_new_game_scene();
    void display_load_game_scene();
    void display_save_scene(bool new_game);
    // Instantiates and attaches the content catalog browser under the debug root.
    void attach_debug_tools();
    // Attaches an unparented screen node under the screen root and tracks it as current.
    void mount_scene(godot::Node* root);
    // Attaches an unparented activity node under the activity root and tracks it as current.
    void mount_activity(godot::Node* root);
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
