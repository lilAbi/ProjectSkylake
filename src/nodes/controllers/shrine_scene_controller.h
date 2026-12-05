#pragma once

#include "game/content/catalog.h"
#include "game/core/ids.h"
#include "game/core/types.h"
#include "game/event/event_bus.h"
#include "godot_cpp/classes/texture_rect.hpp"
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
    // cleanup resources
    void _exit_tree() override;

public:
    // Borrows the runtime's summoning and roster services for shrine actions.
    void configure(GameRuntime& runtime);

private:
    // Emits the request to return to camp.
    void on_back_button_pressed();
    // Reserves the handler for a single summon.
    void on_summon_button_pressed();
    // Reserves the handler for a multi-summon.
    void on_multi_summon_button_pressed();
    // Reserves the handler for the shrine's save action.
    void on_save_button_pressed();
    // Reserves the helper for requesting the specified number of banner pulls.
    void pull(std::int32_t count);
    // Reserves the hook for refreshing the shrine UI from current game state.
    void refresh();

private:
    std::string resource_cost_text(const ResourceBundle& resources, const ContentCatalog& content_catalog);

private:
    Logger* m_logger = Logger::get();
    // game sub systems
    GameRuntime*      m_runtime = nullptr;
    SummoningService* m_summoning_service = nullptr;
    RosterService*    m_roster_service = nullptr;
    // godot objects
    godot::Button*      m_back_button = nullptr;
    godot::Button*      m_summon_button = nullptr;
    godot::Button*      m_multi_summon_button = nullptr;
    godot::Button*      m_save_button = nullptr;
    godot::Label*       m_currency_label = nullptr;
    godot::Label*       m_roster_count_label = nullptr;
    godot::Label*       m_stage_title_label = nullptr;
    godot::TextureRect* m_character_preview = nullptr;
    godot::Label*       m_preview_place_holder_label = nullptr;
    godot::Label*       m_stage_subtitle_label = nullptr;
    godot::Label*       m_character_name_label = nullptr;
    godot::Label*       m_character_class_label = nullptr;
    godot::Label*       m_vitality_label = nullptr;
    godot::Label*       m_strength_label = nullptr;
    godot::Label*       m_defense_label = nullptr;
    godot::Label*       m_agility_label = nullptr;
    godot::Label*       m_intelligence_label = nullptr;
    godot::Label*       m_speed_label = nullptr;
    godot::Label*       m_trait_name_label = nullptr;
    godot::Label*       m_trait_description_label = nullptr;
    godot::Label*       m_drawback_name_label = nullptr;
    godot::Label*       m_drawback_description_label = nullptr;
    godot::Label*       m_growth_label = nullptr;
    godot::Label*       m_cost_label = nullptr;
    godot::Label*       m_status_message_label = nullptr;
    BannerID                   m_banner;
    std::optional<CharacterID> m_last_character;
    Revision                   m_displayed_revision{-1};
    Subscription               m_roster_subscription;
};
