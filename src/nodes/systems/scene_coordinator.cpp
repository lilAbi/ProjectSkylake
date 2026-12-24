#include "scene_coordinator.h"

#include "game/app/game_runtime.h"
#include "nodes/controllers/camp_ui_scene_controller.h"
#include "nodes/controllers/save_scene_controller.h"
#include "nodes/controllers/shrine_scene_controller.h"
#include "nodes/controllers/title_scene_controller.h"
#include "nodes/debug/content_catalog_scene_controller.h"
#include "util/constants.hpp"
#include "util/engine.hpp"
#include "util/godot_bindings.hpp"
#include "util/scene.hpp"


void SceneCoordinator::_bind_methods() {
}

void SceneCoordinator::get_godot_objects() {
    m_screen_root = core::gdcast<godot::Control>(this->get_node_or_null(core::labels::node::Main::ScreenRoot));
    m_activity_root = core::gdcast<godot::Node>(this->get_node_or_null(core::labels::node::Main::ActivityRoot));
    m_debug_root = core::gdcast<godot::Control>(this->get_node_or_null(core::labels::node::Main::DebugRoot));
}

void SceneCoordinator::bind_signals() {
}

void SceneCoordinator::_ready() {
    if (core::Engine::is_editor_active())
        return;
    this->get_godot_objects();
    this->bind_signals();
    if (core::Engine::is_in_debug_mode()) this->attach_debug_tools();
}

void SceneCoordinator::configure(GameRuntime& runtime) {
    m_runtime = &runtime;
}

void SceneCoordinator::display_title_scene() {
    m_logger->debug("[SceneCoordinator] {}() called", __FUNCTION__);
    core::utils::resource::preload::PackedScene<TitleSceneController> title_scene{core::labels::path::scene::ui::title::title};
    const auto                                                        title_scene_controller = title_scene.instantiate();
    if (!title_scene_controller) return;
    if (!m_screen_root) {
        title_scene_controller->queue_free();
        m_logger->error("[SceneCoordinator] ScreenRoot is missing.");
        return;
    }
    core::connect_signal(title_scene_controller, core::labels::signal::TitleSceneController::new_game_requested, callable_mp(this, &SceneCoordinator::display_new_game_scene));
    core::connect_signal(title_scene_controller, core::labels::signal::TitleSceneController::load_game_requested, callable_mp(this, &SceneCoordinator::display_load_game_scene));
    this->clear_scene();
    this->mount_scene(title_scene_controller);
}

void SceneCoordinator::display_camp_scene() {
    m_logger->debug("[SceneCoordinator] {}() called", __FUNCTION__);
    core::utils::resource::preload::PackedScene<CampUISceneController> camp_ui_scene{core::labels::path::scene::ui::camp::camp_ui};
    const auto                                                         camp_ui_scene_controller = camp_ui_scene.instantiate();
    if (!camp_ui_scene_controller) return;
    if (!m_screen_root) {
        camp_ui_scene_controller->queue_free();
        m_logger->error("[SceneCoordinator] ScreenRoot is missing.");
        return;
    }
    core::connect_signal(camp_ui_scene_controller, core::labels::signal::CampUISceneController::shrine_scene_requested, callable_mp(this, &SceneCoordinator::display_shrine_scene));
    this->clear_scene();
    this->mount_scene(camp_ui_scene_controller);
    if (m_runtime && m_runtime->has_profile())
        camp_ui_scene_controller->configure(m_runtime->get_game_state());
}

void SceneCoordinator::display_battle_scene() {
    m_logger->debug("[SceneCoordinator] {}() called", __FUNCTION__);
}

void SceneCoordinator::display_shrine_scene() {
    if (!m_runtime) return;
    m_logger->debug("[SceneCoordinator] {}() called", __FUNCTION__);
    core::utils::resource::preload::PackedScene<ShrineSceneController> shrine_scene{core::labels::path::scene::ui::summon::shrine};
    const auto                                                         shrine_scene_controller = shrine_scene.instantiate();
    if (!shrine_scene_controller) return;
    if (!m_screen_root) {
        shrine_scene_controller->queue_free();
        m_logger->error("[SceneCoordinator] ScreenRoot is missing.");
        return;
    }
    core::connect_signal(shrine_scene_controller, core::labels::signal::ShrineSceneController::camp_ui_scene_requested, callable_mp(this, &SceneCoordinator::display_camp_scene));
    shrine_scene_controller->configure(*m_runtime);
    this->clear_scene();
    this->mount_scene(shrine_scene_controller);
}

void SceneCoordinator::display_new_game_scene() {
    display_save_scene(true);
}

void SceneCoordinator::display_load_game_scene() {
    display_save_scene(false);
}

void SceneCoordinator::display_save_scene(bool new_game) {
    if (!m_runtime) return;
    m_logger->debug("[SceneCoordinator] {}() called", __FUNCTION__);
    core::utils::resource::preload::PackedScene<SaveSceneController> save_scene{core::labels::path::scene::ui::title::save};
    const auto                                                       save_scene_controller = save_scene.instantiate();
    if (!save_scene_controller) return;
    if (!m_screen_root) {
        save_scene_controller->queue_free();
        m_logger->error("[SceneCoordinator] ScreenRoot is missing.");
        return;
    }
    save_scene_controller->configure(*m_runtime, new_game ? SaveSceneController::Mode::NewGame : SaveSceneController::Mode::LoadGame);
    core::connect_signal(save_scene_controller, core::labels::signal::SaveSceneController::start_game_requested, callable_mp(this, &SceneCoordinator::display_camp_scene));
    core::connect_signal(save_scene_controller, core::labels::signal::SaveSceneController::game_title_requested, callable_mp(this, &SceneCoordinator::display_title_scene));
    this->clear_scene();
    this->mount_scene(save_scene_controller);
}

void SceneCoordinator::attach_debug_tools() {
    m_logger->debug("[SceneCoordinator] {}() called", __FUNCTION__);
    core::utils::resource::preload::PackedScene<ContentCatalogSceneController> content_catalog_scene{core::labels::path::scene::debug::content_catalog};
    const auto                                                                 content_catalog_scene_controller = content_catalog_scene.instantiate();
    if (!m_debug_root || !content_catalog_scene_controller) {
        if (content_catalog_scene_controller) content_catalog_scene_controller->queue_free();
        return;
    }
    m_debug_root->add_child(content_catalog_scene_controller);
    content_catalog_scene_controller->set_unique_name_in_owner(true);
}

void SceneCoordinator::mount_scene(godot::Node* root) {
    runtime_assert(m_screen_root != nullptr);
    runtime_assert(root != nullptr);
    runtime_assert(root->get_parent() == nullptr);
    runtime_assert(m_current_scene == nullptr);
    m_screen_root->add_child(root);
    m_current_scene = root;
}

void SceneCoordinator::mount_activity(godot::Node* root) {
    runtime_assert(m_activity_root != nullptr);
    runtime_assert(root != nullptr);
    runtime_assert(root->get_parent() == nullptr);
    runtime_assert(m_current_activity == nullptr);
    m_activity_root->add_child(root);
    m_current_activity = root;
}

void SceneCoordinator::clear_scene() {
    if (m_current_scene == nullptr) {
        return;
    }
    runtime_assert(m_screen_root != nullptr);
    runtime_assert(m_current_scene->get_parent() == m_screen_root);
    m_screen_root->remove_child(m_current_scene);
    m_current_scene->queue_free();
    m_current_scene = nullptr;
}

void SceneCoordinator::clear_activity() {
    if (m_current_activity == nullptr) {
        return;
    }
    runtime_assert(m_activity_root != nullptr);
    runtime_assert(m_current_activity->get_parent() == m_activity_root);
    m_activity_root->remove_child(m_current_activity);
    m_current_activity->queue_free();
    m_current_activity = nullptr;
}