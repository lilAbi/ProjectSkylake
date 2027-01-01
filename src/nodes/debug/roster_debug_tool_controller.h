#ifndef PROJECTSKYLAKE_ROSTER_DEBUG_TOOL_CONTROLLER_H
#define PROJECTSKYLAKE_ROSTER_DEBUG_TOOL_CONTROLLER_H

#include "debug_tool_controller.h"
#include "godot_cpp/classes/button.hpp"
#include "godot_cpp/classes/confirmation_dialog.hpp"
#include "godot_cpp/classes/item_list.hpp"
#include "godot_cpp/classes/label.hpp"
#include "godot_cpp/classes/rich_text_label.hpp"

// Inspect a selected character by stable ID. Destructive operations require confirmation.
class RosterDebugToolController : public DebugToolController {
    GDCLASS(RosterDebugToolController, DebugToolController)

protected:
    static void _bind_methods() {}

private:
    inline void get_godot_objects();
    inline void bind_signals();

public:
    void _ready() override;

private:
    void refresh(GameRuntime& game_runtime) override;
    void on_deactivated() override;
    void select_character(std::int64_t index);
    void request_clear();
    void confirm_clear();
    void cancel_clear();

    std::vector<CharacterID>   m_ids;
    std::optional<CharacterID> m_selected;
    std::optional<Revision>    m_pending;
    godot::ItemList*           m_list = nullptr;
    godot::Label*              m_count = nullptr;
    godot::Label*              m_title = nullptr;
    godot::RichTextLabel*      m_details = nullptr;
    godot::Button*             m_clear = nullptr;
    godot::ConfirmationDialog* m_confirm = nullptr;
    godot::Label*              m_status = nullptr;
};

#endif //PROJECTSKYLAKE_ROSTER_DEBUG_TOOL_CONTROLLER_H
