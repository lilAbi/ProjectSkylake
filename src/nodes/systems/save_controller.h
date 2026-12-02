#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

// Provides a Godot scene node for future save orchestration.
class SaveController : public godot::Node {
    GDCLASS(SaveController, godot::Node)
public:
    // Uses default initialization for the save controller.
    SaveController() = default;
    // Uses default destruction for the save controller.
    ~SaveController() override = default;

protected:
    // Provides the Godot binding hook. No bindings are registered here yet.
    static void _bind_methods();

public:
    // Provides a placeholder for scene-dependent initialization.
    void _ready() override;
};
