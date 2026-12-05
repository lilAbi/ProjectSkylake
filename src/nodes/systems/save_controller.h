#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

// Provides a Godot scene node for future save orchestration.
class SaveController : public godot::Node {
    GDCLASS(SaveController, godot::Node)
public:
    SaveController() = default;
    ~SaveController() override = default;

protected:
    // Provides the Godot binding hook. No bindings are registered here yet.
    static void _bind_methods();

public:
    void _ready() override;
};
