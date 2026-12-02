#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

// Provides a Godot scene node for future centralized input handling.
class InputController : public godot::Node {
    GDCLASS(InputController, godot::Node)
public:
    // Uses default initialization for the input controller.
    InputController() = default;
    // Uses default destruction for the input controller.
    ~InputController() override = default;

protected:
    // Provides the Godot binding hook. No bindings are registered here yet.
    static void _bind_methods();

public:
    // Provides a placeholder for scene-dependent initialization.
    void _ready() override;
};
