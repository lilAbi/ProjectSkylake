#ifndef PROJECTSKYLAKE_SAVE_DEBUG_TOOL_CONTROLLER_H
#define PROJECTSKYLAKE_SAVE_DEBUG_TOOL_CONTROLLER_H

#include "debug_tool_controller.h"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/confirmation_dialog.hpp>
#include <godot_cpp/classes/label.hpp>

#include <array>
#include <optional>

// Reads slot metadata through SaveService. Only the active slot can be written or reloaded.
class SaveDebugToolController : public DebugToolController {
    GDCLASS(SaveDebugToolController, DebugToolController)

protected:
    static void _bind_methods() {}

private:
    inline void get_godot_objects();
    inline void bind_signals();

public:
    void _ready() override;

private:
    void refresh(GameRuntime& runtime) override;
    void on_deactivated() override;
    void refresh_slots();
    void save_now();
    void request_reload();
    void confirm_reload();
    void cancel_reload();

private:
    std::optional<Revision>      m_pending;
    std::array<godot::Label*, 3> m_slots{};
    godot::Button*               m_save = nullptr;
    godot::Button*               m_reload = nullptr;
    godot::Button*               m_scan = nullptr;
    godot::ConfirmationDialog*   m_confirm = nullptr;
    godot::Label*                m_status = nullptr;
};

#endif //PROJECTSKYLAKE_SAVE_DEBUG_TOOL_CONTROLLER_H
