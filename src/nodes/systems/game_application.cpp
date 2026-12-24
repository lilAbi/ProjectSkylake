#include "game_application.h"

#include "nodes/debug/content_catalog_scene_controller.h"
#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/engine.hpp"

#include "godot_cpp/classes/project_settings.hpp"
#include "game/content/json_content_source.h"

void GameApplication::_bind_methods() {
}

void GameApplication::get_godot_objects() {
    m_scene_coordinator = core::gdcast<SceneCoordinator>(this->get_node_or_null(core::labels::node::Main::SceneCoordinator));
    m_save_controller = core::gdcast<SaveController>(this->get_node_or_null(core::labels::node::Main::SaveController));
    m_input_controller = core::gdcast<InputController>(this->get_node_or_null(core::labels::node::Main::InputController));
    m_audio_controller = core::gdcast<AudioController>(this->get_node_or_null(core::labels::node::Main::AudioController));
    m_debug_root = core::gdcast<godot::Control>(this->get_node_or_null(core::labels::node::Main::DebugRoot));
}

void GameApplication::bind_signals() {
}

void GameApplication::_enter_tree() {
    if (core::Engine::is_editor_active())
        return;
    m_logger->debug("[GameApplication] {}() called", __FUNCTION__);
    // grab path to local game save directory
    const auto directory = godot::ProjectSettings::get_singleton()->globalize_path("user://saves").utf8();
    // create GameRuntime
    m_runtime = std::make_unique<GameRuntime>(std::filesystem::path(std::u8string(directory.ptr(), directory.ptr() + directory.length())));
    JSONContentSource content{"res://content/catalog.json"};
    if (std::holds_alternative<Error>(m_runtime->initialize(content))) {
        m_runtime.reset();
        return;
    }
    m_logger->print("[GameApplication] GameRuntime object initialized");
}

void GameApplication::_exit_tree() {
    if (core::Engine::is_editor_active())
        return;
    m_logger->debug("[GameApplication] {}() called", __FUNCTION__);
    if (m_runtime) {
        (void)m_runtime->shutdown();
        m_runtime.reset();
    }
}

void GameApplication::_ready() {
    if (core::Engine::is_editor_active())
        return;
    m_logger->debug("[GameApplication] {}() called", __FUNCTION__);
    this->get_godot_objects();
    this->bind_signals();
    //pass the Runtime object to the scene coordinator
    if (!m_runtime || !m_scene_coordinator) {
        m_logger->error("[GameApplication] Startup blocked: runtime or coordinator unavailable.");
        return;
    }
    m_scene_coordinator->configure(*m_runtime);
    m_logger->print("[GameApplication] Passed GameRuntime object to SceneCoordinator");
}

void GameApplication::_process(double delta) {
    if (!m_runtime || core::Engine::is_editor_active()) {
        return;
    }
    try {
        const auto stats = m_runtime->get_event_bus().dispatch_pending(256);
        (void)stats;
    } catch (const std::exception& error) {
        m_logger->error("[GameApplication] Event callback failed: {}", error.what());
    } catch (...) {
        m_logger->error("[GameApplication] Event callback failed with an unknown exception");
    }
}

void GameApplication::start_game() {
    if (!m_runtime || !m_scene_coordinator) {
        return;
    }
    m_logger->debug("[GameApplication] {}() called", __FUNCTION__);
    m_logger->print("[GameApplication] Display Title Scene");
    m_scene_coordinator->display_title_scene();
}

/*
void GameApplication::start_game() {
    if (!m_runtime || !m_scene_coordinator) {
        return;
    }
    m_logger->debug("[GameApplication] {}() called", __FUNCTION__);
    m_logger->print("[GameApplication] Configuring Debug Tools");
    this->configure_debug();
    m_logger->print("[GameApplication] Display Title Scene");
    m_scene_coordinator->display_title_scene();
}
*/

void GameApplication::configure_debug() {
    if (!core::Engine::is_in_debug_mode() || !m_debug_root)
        return;
    auto* browser = core::utils::gdcast<ContentCatalogSceneController>(m_debug_root->get_node_or_null(core::labels::node::Main::ContentCatalog));
    if (browser) {
        browser->configure(m_runtime->get_content_catalog());
        m_logger->print("[GameApplication] Configured Debug Tools");
    }
}