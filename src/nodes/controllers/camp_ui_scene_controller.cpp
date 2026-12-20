#include "camp_ui_scene_controller.h"

#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/engine.hpp"
#include "util/godot_bindings.hpp"

void CampUISceneController::_bind_methods() {
    core::add_signal<CampUISceneController>(godot::MethodInfo(core::labels::signal::CampUISceneController::shrine_scene_requested));
}

void CampUISceneController::get_godot_objects() {
    m_barracks_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::CampUI::BarracksButton));
    m_war_table_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::CampUI::WarTableButton));
    m_forge_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::CampUI::ForgeButton));
    m_campfire_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::CampUI::CampfireButton));
    m_adventure_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::CampUI::AdventureButton));
    m_shrine_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::CampUI::ShrineButton));
    m_points_display = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::CampUI::PointsDisplay));
    m_summon_currency_display = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::CampUI::SummonCurrencyDisplay));
    m_floor_progress_display = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::CampUI::FloorProgressDisplay));
}

void CampUISceneController::bind_signals() {
    core::connect_signal(m_barracks_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &CampUISceneController::on_barracks_button_pressed));
    core::connect_signal(m_war_table_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &CampUISceneController::on_war_table_button_pressed));
    core::connect_signal(m_forge_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &CampUISceneController::on_forge_button_pressed));
    core::connect_signal(m_campfire_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &CampUISceneController::on_campfire_button_pressed));
    core::connect_signal(m_adventure_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &CampUISceneController::on_adventure_button_pressed));
    core::connect_signal(m_shrine_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &CampUISceneController::on_shrine_button_pressed));
}

void CampUISceneController::_ready() {
    if (core::Engine::is_editor_active())
        return;
    this->get_godot_objects();
    this->bind_signals();
}

void CampUISceneController::configure(const GameState& state) {
    m_points_display->set_text(godot::String::num_int64(state.m_wallet.get_balance_for_resource(ResourceID{"resource.points"})));
    m_summon_currency_display->set_text(godot::String::num_int64(state.m_wallet.get_balance_for_resource(ResourceID{"resource.summon_token"})));
    m_floor_progress_display->set_text(godot::String::num_uint64(state.m_progression.m_highest_completed.m_value + 1));
}

void CampUISceneController::on_barracks_button_pressed() {
    m_logger->debug("[CampUISceneController] {}() called", __FUNCTION__);
}

void CampUISceneController::on_war_table_button_pressed() {
    m_logger->debug("[CampUISceneController] {}() called", __FUNCTION__);
}

void CampUISceneController::on_forge_button_pressed() {
    m_logger->debug("[CampUISceneController] {}() called", __FUNCTION__);
}

void CampUISceneController::on_campfire_button_pressed() {
    m_logger->debug("[CampUISceneController] {}() called", __FUNCTION__);
}

void CampUISceneController::on_adventure_button_pressed() {
    m_logger->debug("[CampUISceneController] {}() called", __FUNCTION__);
}

void CampUISceneController::on_shrine_button_pressed() {
    m_logger->debug("[CampUISceneController] {}() called", __FUNCTION__);
    this->emit_signal(core::labels::signal::CampUISceneController::shrine_scene_requested);
}