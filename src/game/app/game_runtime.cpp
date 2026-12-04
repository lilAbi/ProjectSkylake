#include "game_runtime.h"

#include "game/content/json_content_source.h"
#include "godot_cpp/classes/project_settings.hpp"

GameRuntime::GameRuntime() {
    const auto directory = godot::ProjectSettings::get_singleton()->globalize_path("user://saves").utf8();
    m_save_store = std::make_unique<FilesystemSaveStore>(std::filesystem::path(directory.ptr()));
}

Result<void> GameRuntime::initialize() {
    m_logger->print("[GameRuntime] {}() called", __FUNCTION__);
    // load and extract pre-defined game content data from manifest file
    auto catalog_data = JSONContentSource{"res://content/catalog.json"}.load();
    if (const auto* catalog_data_error = std::get_if<Error>(&catalog_data)) {
        return *catalog_data_error;
    }
    m_logger->print("[GameRuntime] Catalog data loaded.");
    // build "ContentCatalog" with loaded data
    auto catalog = ContentCatalog::build(std::get<CatalogData>(std::move(catalog_data)));
    if (const auto* catalog_error = std::get_if<Error>(&catalog)) {
        return *catalog_error;
    }
    m_content_catalog = std::move(std::get<ContentCatalog>(std::move(catalog)));
    m_logger->print("[GameRuntime] Content Catalog created.");
    m_initialized = true;
    return std::monostate{};
}

Result<void> GameRuntime::new_game(const NewGameRequest& new_game_request) {
    m_logger->print("[GameRuntime] {}() called", __FUNCTION__);
    //check if an ongoing battle is happening
    if (!m_reservations.m_battle_characters.empty()) {
        return Error{
            .m_code = Error_code::busy,
            .m_message = "Finish the active battle before replacing the profile."
        };
    }
    //validate wallet has the correct resources
    auto new_wallet = ResourceWallet::create_wallet(new_game_request.m_starting_resources);
    if (const auto* error = std::get_if<Error>(&new_wallet)) {
        return *error;
    }
    //create a new game state
    GameState new_game_state;
    new_game_state.m_profile = {
        .m_profile_id = new_game_request.m_profile_id,
        .m_display_name = new_game_request.m_display_name,
        .m_master_seed = new_game_request.m_master_seed
    };
    new_game_state.m_wallet = std::get<ResourceWallet>(std::move(new_wallet));
    if (!m_content_catalog.regions().empty()) {
        new_game_state.m_progression.m_region = m_content_catalog.regions().front().m_id;
    }
    //set the state
    m_game_state = std::move(new_game_state);
    m_reservations = {};
    m_profile_active = true;
    m_slot = SaveSlot{0};
    ++m_revision.m_value;
    (void)notify_on_roster_changed(m_context);
    return std::monostate{};
}

Result<void> GameRuntime::load_profile(SaveSlot slot) {
    m_logger->print("[GameRuntime] {}() called", __FUNCTION__);
    if (!m_initialized || !m_event_bus.is_owner_thread() || m_event_bus.is_shutting_down()) {
        return Error{
            .m_code = Error_code::not_configured,
            .m_message = "Initialize the runtime before loading, on its owner thread."
        };
    }
    if (!m_reservations.m_battle_characters.empty()) {
        return Error{
            .m_code = Error_code::busy,
            .m_message = "Finish the active battle before loading."
        };
    }
    if (m_revision.m_value == std::numeric_limits<std::int64_t>::max()) {
        return Error{
            .m_code = Error_code::overflow,
            .m_message = "Session revision exhausted."
        };
    }
    auto loaded = m_saves_service.load_candidate(slot);
    if (const auto* error = std::get_if<Error>(&loaded)) {
        return *error;
    }
    auto candidate = std::get<LoadCandidate>(std::move(loaded));
    ActivityReservations reservations;
    for (const auto& assignment : candidate.m_state.m_idle.m_assignments) {
        for (const auto& id : candidate.m_state.m_teams.m_teams.at(assignment.m_team_id).m_slots) {
            if (id) {
                reservations.m_idle_characters.insert(*id);
            }
        }
    }
    m_game_state = std::move(candidate.m_state);
    m_reservations = std::move(reservations);
    m_slot = slot;
    m_profile_active = true;
    ++m_revision.m_value;
    (void)notify_on_roster_changed(m_context);
    return std::monostate{};
}

Result<void> GameRuntime::save_profile() {
    if (!m_event_bus.is_owner_thread() || !m_profile_active || m_event_bus.is_shutting_down()) {
        return Error{
            .m_code = Error_code::not_configured,
            .m_message = "No live profile available to save on this thread."
        };
    }
    return m_saves_service.save(m_slot, m_game_state);
}

Result<void> GameRuntime::shutdown() {
    m_logger->print("[GameRuntime] {}() called", __FUNCTION__);
    if (!m_event_bus.is_owner_thread()) {
        return Error{
            .m_code = Error_code::invalid_phase,
            .m_message = "Shutdown must run on the runtime owner thread."
        };
    }
    if (m_event_bus.is_shutting_down()) {
        return std::monostate{};
    }
    Result<void> saved_result = m_profile_active ? this->save_profile() : std::monostate{};
    m_event_bus.shutdown();
    m_profile_active = false;
    return saved_result;
}

const GameState& GameRuntime::get_state() const {
    return m_game_state;
}

const ContentCatalog& GameRuntime::get_content() const {
    return m_content_catalog;
}

EventBus& GameRuntime::get_event_bus() {
    return m_event_bus;
}

RosterService& GameRuntime::get_roster_service() {
    return m_roster_service;
}

SummoningService& GameRuntime::get_summoning_service() {
    return m_summoning_service;
}

EquipmentService& GameRuntime::get_equipment_service() {
    return m_equipment_service;
}

CharacterProgressionService& GameRuntime::get_character_progression_service() {
    return m_character_progression_service;
}

CraftingService& GameRuntime::get_crafting_service() {
    return m_crafting_service;
}

CampService& GameRuntime::get_camp_service() {
    return m_camp_service;
}

ProgressionService& GameRuntime::get_progression_service() {
    return m_progression_service;
}

BattleApplicationService& GameRuntime::get_battles_service() {
    return m_battles_service;
}

IdleProgressionService& GameRuntime::get_idle_service() {
    return m_idle_service;
}

SaveService& GameRuntime::get_save_service() {
    return m_saves_service;
}

ActivityCoordinator& GameRuntime::get_activities() {
    return m_activities;
}

Revision GameRuntime::get_revision() const noexcept {
    return m_revision;
}

bool GameRuntime::has_profile() const noexcept {
    return m_profile_active;
}