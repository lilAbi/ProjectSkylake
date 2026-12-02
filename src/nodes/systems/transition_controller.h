#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

// Provides a Godot scene node for future scene transition effects.
class TransitionController : public godot::Node {
    GDCLASS(TransitionController, godot::Node)
public:
    // Uses default initialization for the transition controller.
    TransitionController() = default;
    // Uses default destruction for the transition controller.
    ~TransitionController() override = default;

protected:
    // Provides the Godot binding hook. No bindings are registered here yet.
    static void _bind_methods();

public:
    // Provides a placeholder for scene-dependent initialization.
    void _ready() override;
};
