#ifndef PROJECTSKYLAKE_DEBUG_TOOL_CONTROLLER_H
#define PROJECTSKYLAKE_DEBUG_TOOL_CONTROLLER_H

#include "game/app/game_runtime.h"

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/core/class_db.hpp>

// Lifecycle for a tree-owned tool scene. Only the active tool borrows the runtime.
class DebugToolController : public godot::Control {
    GDCLASS(DebugToolController, godot::Control)

public:
    DebugToolController() = default;
    ~DebugToolController() override = default;

protected:
    static void _bind_methods() {}

public:
    // Called once after the tool is parented. Return false for an incomplete scene.
    virtual bool bind_controls() = 0;
    void         activate(GameRuntime& runtime);
    void         deactivate();
    void         refresh_if_changed();

protected:
    // Called on activation and whenever the active game's revision changes.
    virtual void refresh(GameRuntime& runtime) = 0;
    // Release subscriptions and close outstanding prompts here.
    virtual void on_deactivated() {}
    // getters
    [[nodiscard]] GameRuntime* get_runtime() const;
    [[nodiscard]] Revision     get_displayed_revision() const;

private:
    GameRuntime* m_runtime = nullptr;
    Revision     m_displayed_revision{-1};
};

#endif //PROJECTSKYLAKE_DEBUG_TOOL_CONTROLLER_H
