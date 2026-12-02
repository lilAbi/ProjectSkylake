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
#include "game/event/event_bus.h"
#include "game/generation/character_generation.h"
#include "game/generation/encounter_generation.h"
#include "game/generation/item_generator.h"
#include "game/generation/reward_generator.h"
#include "game/state/game_state.h"
#include "util/console.hpp"

// Owns the active game state, content catalog, event bus, and application services.
class GameRuntime {
    friend class SceneCoordinator;

public:
    // Uses default initialization for the game runtime.
    GameRuntime() = default;
    // Uses default destruction for the game runtime.
    ~GameRuntime() = default;

    //initialize the game runtime
    // Loads the content manifest and installs the validated catalog.
    Result<void> initialize();
    // Creates and activates a fresh profile with the requested seed and starting resources.
    Result<void> new_game(const NewGameRequest& new_game_request);
    // Reserves the entry point for loading a slot. Currently returns success without loading.
    Result<void> load_profile(SaveSlot slot);
    // Reserves the entry point for saving the active profile. Currently returns success without writing.
    Result<void> save_profile();
    // Provides the wiring point for a save store. Currently a no-op.
    void         configure_save_store(ISaveStore& store);
    // On the owner thread, calls the save hook for an active profile and shuts down the event bus.
    Result<void> shutdown();

    // Borrows the runtime's current game state.
    const GameState&             get_state() const;
    // Borrows the runtime's loaded content catalog.
    const ContentCatalog&        get_content() const;
    // Provides access to the runtime-owned event bus.
    EventBus&                    get_event_bus();
    // Provides access to the runtime-owned roster service.
    RosterService&               get_roster_service();
    // Provides access to the runtime-owned summoning service.
    SummoningService&            get_summoning_service();
    // Provides access to the runtime-owned equipment service.
    EquipmentService&            get_equipment_service();
    // Provides access to the runtime-owned character progression service.
    CharacterProgressionService& get_character_progression_service();
    // Provides access to the runtime-owned crafting service.
    CraftingService&             get_crafting_service();
    // Provides access to the runtime-owned camp service.
    CampService&                 get_camp_service();
    // Provides access to the runtime-owned progression service.
    ProgressionService&          get_progression_service();
    // Provides access to the runtime-owned battle application service.
    BattleApplicationService&    get_battles_service();
    // Provides access to the runtime-owned idle progression service.
    IdleProgressionService&      get_idle_service();
    // Provides access to the runtime-owned save service.
    SaveService&                 get_save_service();
    // Provides access to the runtime-owned navigation coordinator.
    ActivityCoordinator&         get_activities();
    // Returns the current game-state revision.
    Revision                     get_revision() const noexcept;
    // Reports whether a profile is active.
    bool                         has_profile() const noexcept;

private:
    Logger*              m_logger = Logger::get();
    GameState            m_game_state{};
    ContentCatalog       m_content_catalog{};
    EventBus             m_event_bus{};
    ActivityReservations m_reservations{};
    Revision             m_revision{};
    RandomStreamFactory  m_rng{};
    ServiceContext       m_context{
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
    SaveService                 m_saves_service;
    ActivityCoordinator         m_activities{m_progression_service, m_roster_service, m_battles_service};
    // metadata
    bool     m_profile_active = false;
    bool     m_initialized = false;
    SaveSlot m_slot{0};
};

#endif //PROJECTSKYLAKE_GAME_RUNTIME_H
