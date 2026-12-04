#pragma once

#include "game/core/ids.h"
#include "game/core/types.h"
#include "game/event/event_bus.h"
#include "util/console.hpp"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {
    class Label;
}
class RosterService;
class SummoningService;
class GameRuntime;

// Connects the shrine UI to camp navigation and provides hooks for roster and summoning actions.
class ShrineSceneController : public godot::Control {
    GDCLASS(ShrineSceneController, godot::Control)
public:
    // Uses default initialization for the shrine scene controller.
    ShrineSceneController() = default;
    // Uses default destruction for the shrine scene controller.
    ~ShrineSceneController() override = default;

protected:
    // Registers the return-to-camp signal with Godot.
    static void _bind_methods();

private:
    // Resolves the scene's Back button.
    inline void get_godot_objects();
    // Connects the Back button to its navigation handler.
    inline void bind_signals();

public:
    // Resolves scene nodes and connects signals when the scene is ready at runtime.
    void _ready() override;
    // void update on screen visuals
    void _process(double delta) override;
    // disconnect
    void _exit_tree() override;


public:
    // Borrows the runtime's summoning and roster services for shrine actions.
    void configure(GameRuntime& runtime);

private:
    // Emits the request to return to camp.
    void          on_back_button_pressed();
    // Reserves the handler for a single summon.
    void          on_summon_button_pressed();
    // Reserves the handler for a multi-summon.
    void          on_multi_summon_button_pressed();
    // Reserves the handler for the shrine's save action.
    void          on_save_game_button_pressed();
    // Reserves the helper for requesting the specified number of banner pulls.
    void          pull(std::int32_t count);
    // Reserves the hook for refreshing the shrine UI from current game state.
    void          refresh();
    // Declares lookup of a shrine label by its scene-unique name.
    godot::Label* label(const char* unique_name) const;

private:
    Logger*                    m_logger = Logger::get();
    GameRuntime*               m_runtime = nullptr;
    SummoningService*          m_summoning_service = nullptr;
    RosterService*             m_roster_service = nullptr;
    godot::Button*             m_back_button = nullptr;
    godot::Button*             m_summon_button = nullptr;
    godot::Button*             m_multi_summon_button = nullptr;
    godot::Button*             m_save_button = nullptr;
    BannerID                   m_banner;
    std::optional<CharacterID> m_last_character;
    Revision                   m_displayed_revision{-1};
    Subscription               m_roster_subscription;
};
