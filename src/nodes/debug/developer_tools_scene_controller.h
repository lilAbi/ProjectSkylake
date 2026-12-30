#ifndef PROJECTSKYLAKE_DEVELOPER_TOOLS_SCENE_CONTROLLER_H
#define PROJECTSKYLAKE_DEVELOPER_TOOLS_SCENE_CONTROLLER_H

#include "debug_tool_controller.h"
#include "godot_cpp/classes/item_list.hpp"

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/core/class_db.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

// Persistent overlay under DebugRoot. The scene tree owns the cached tool instances.
class DeveloperToolsSceneController : public godot::Control {
    GDCLASS(DeveloperToolsSceneController, godot::Control)

public:
    void configure(GameRuntime& runtime, godot::Control* screen_root);
    void shutdown();
    void _ready() override;
    void _exit_tree() override;
    void _process(double delta) override;
    void _input(const godot::Ref<godot::InputEvent>& event) override;

protected:
    static void _bind_methods() {}

private:
    void open_workspace(std::size_t index);
    void close_workspace();
    void select_tool(std::int64_t index);
    void update_header();

    GameRuntime*                           m_runtime = nullptr;
    godot::ItemList*                       m_navigation = nullptr;
    godot::Control*                        m_host = nullptr;
    godot::Label*                          m_profile = nullptr;
    godot::Label*                          m_failure = nullptr;
    std::vector<DebugToolController*>      m_instances;
    DebugToolController*                   m_active = nullptr;
    std::size_t                            m_selected = 0;
    std::int64_t                           m_revision = -1;
    std::uint64_t                          m_screen_id = 0;
    std::uint64_t                          m_focus_id = 0;
    godot::Control::FocusBehaviorRecursive m_screen_focus = FOCUS_BEHAVIOR_INHERITED;
};
#endif //PROJECTSKYLAKE_DEVELOPER_TOOLS_SCENE_CONTROLLER_H
