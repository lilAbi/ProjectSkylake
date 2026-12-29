#ifndef PROJECTSKYLAKE_GAME_RUNTIME_H
#define PROJECTSKYLAKE_GAME_RUNTIME_H

#include "activity_coordinator.h"
#include "battle_application_service.h"
#include "camp_service.h"
#include "character_progression_service.h"
#include "crafting_service.h"
#include "equipment_service.h"
#include "requests.h"
#include "save_service.h"
#include "service_context.h"
#include "summoning_service.h"
#include "idle_progression_service.h"
#include "progression_service.h"
#include "roster_service.h"
#include "game/content/catalog.h"
#include "game/content/content_source.h"
#include "game/core/results.h"
#include "game/core/types.h"
#ifdef SKYLAKE_DEBUG_TOOLS
#include "game/debug/debug_service.h"
#include <optional>
#endif
#include "game/event/event_bus.h"
#include "game/generation/character_generation.h"
#include "game/generation/encounter_generation.h"
#include "game/generation/item_generator.h"
#include "game/generation/reward_generator.h"
#include "game/persistence/file_system_save_store.h"
#include "game/state/game_state.h"
#include "util/console.hpp"

// Owns the active game state, content catalog, event bus, and application services.
class GameRuntime {

public:
    explicit GameRuntime(std::filesystem::path save_directory);
    ~GameRuntime() = default;
    // Loads and validates content once, on the runtime owner thread.
    Result<void> initialize(IContentSource& source);
    // Creates and activates a fresh profile with the requested seed and starting resources.
    Result<void> new_game(SaveSlot slot, const NewGameRequest& new_game_request);
    // Loads and validates a candidate before replacing the active profile.
    Result<void> load_profile(SaveSlot slot);
    // Persists the active profile to its current slot.
    Result<void> save_profile();
    // On the owner thread, calls the save hook for an active profile and shuts down the event bus.
    Result<void> shutdown();

    const GameState&             get_game_state() const;
    const ContentCatalog&        get_content_catalog() const;
    EventBus&                    get_event_bus();
    RosterService&               get_roster_service();
    SummoningService&            get_summoning_service();
    EquipmentService&            get_equipment_service();
    CharacterProgressionService& get_character_progression_service();
    CraftingService&             get_crafting_service();
    CampService&                 get_camp_service();
    ProgressionService&          get_progression_service();
    BattleApplicationService&    get_battles_service();
    IdleProgressionService&      get_idle_service();
    SaveService&                 get_save_service();
    ActivityCoordinator&         get_activities();
    // Returns the current game-state revision.
    Revision get_revision() const noexcept;
    // Reports whether a profile is active.
    bool has_profile() const noexcept;

#ifdef SKYLAKE_DEBUG_TOOLS
    // No slot is active on the title screen, even though m_slot has a default.
    [[nodiscard]] std::optional<SaveSlot> get_active_slot() const noexcept {
        return m_profile_active ? std::optional{m_slot} : std::nullopt;
    }
    debug::DebugService& get_debug_service() noexcept {
        return m_debug_service;
    }
#endif

private:
    Logger*              m_logger = Logger::get();
    EventBus             m_event_bus{};
    FilesystemSaveStore  m_save_store;
    ContentCatalog       m_content_catalog{};
    RandomStreamFactory  m_rng{};
    GameState            m_game_state{};
    ActivityReservations m_reservations{};
    Revision             m_revision{};
    //Service Context
    ServiceContext m_context{
        .m_game_state = m_game_state,
        .m_content_catalog = m_content_catalog,
        .m_events = m_event_bus,
        .m_revision = m_revision,
        .m_reservations = m_reservations,
        .m_rng = m_rng
    };
    //domain/application helpers
    CharacterGenerator m_character_generator{m_content_catalog};
    EncounterGenerator m_encounter_generator{m_content_catalog};
    ItemGenerator      m_item_generator;
    RewardGenerator    m_reward_generator;
    //application services
    RosterService               m_roster_service{m_context};
    SummoningService            m_summoning_service{m_context, m_character_generator};
    EquipmentService            m_equipment_service{m_context};
    CharacterProgressionService m_character_progression_service{m_context};
    CraftingService             m_crafting_service{m_context, m_item_generator};
    CampService                 m_camp_service{m_context};
    ProgressionService          m_progression_service{m_context};
    BattleApplicationService    m_battles_service{m_context, m_encounter_generator, m_reward_generator};
    IdleProgressionService      m_idle_service{m_context};
    SaveService                 m_saves_service{m_save_store, m_content_catalog};
    ActivityCoordinator         m_activities{m_progression_service, m_roster_service, m_battles_service};
#ifdef SKYLAKE_DEBUG_TOOLS
    debug::DebugService m_debug_service{m_context};
#endif
    // metadata
    bool     m_profile_active = false;
    bool     m_initialized = false;
    SaveSlot m_slot{1};
};

#endif //PROJECTSKYLAKE_GAME_RUNTIME_H
