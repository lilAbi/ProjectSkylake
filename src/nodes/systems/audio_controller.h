#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

// Provides a Godot scene node for future audio control.
class AudioController : public godot::Node {
    GDCLASS(AudioController, godot::Node)
public:
    AudioController() = default;
    ~AudioController() override = default;

protected:
    // Provides the Godot binding hook. No bindings are registered here yet.
    static void _bind_methods();

public:
    void _ready() override;
};
