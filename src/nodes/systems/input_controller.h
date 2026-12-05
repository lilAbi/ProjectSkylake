#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

// Provides a Godot scene node for future centralized input handling.
class InputController : public godot::Node {
    GDCLASS(InputController, godot::Node)
public:
    InputController() = default;
    ~InputController() override = default;

protected:
    // Provides the Godot binding hook. No bindings are registered here yet.
    static void _bind_methods();

public:
    void _ready() override;
};
