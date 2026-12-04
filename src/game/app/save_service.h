#ifndef PROJECTSKYLAKE_SAVE_SERVICE_H
#define PROJECTSKYLAKE_SAVE_SERVICE_H

#include "game/core/results.h"
#include "game/persistence/json_save_codec.h"
#include "game/persistence/save_mapper.h"
#include "game/persistence/save_store.h"
#include "game/persistence/save_types.h"

// Declares the application-level save, load, listing, and deletion operations.
class SaveService {
public:
    //SaveService(ISaveStore&, const ISaveCodec&, const MigrationRegistry&, const SaveMapper&, const ContentCatalog&, const IClock&);
    // Uses default initialization for the save service.
    SaveService(ISaveStore& store, const ContentCatalog& content) : m_store(store), m_content(content) {}
    // Uses default destruction for the save service.
    ~SaveService() = default;
    // Declares writing the supplied game state to a slot.
    Result<void> save(SaveSlot slot, const GameState& game_state);
    // Declares reading a slot into a candidate state for the caller to activate.
    Result<LoadCandidate> load_candidate(SaveSlot slot);
    // Declares listing save slots and their metadata.
    Result<std::vector<SaveSlotInfo>> slots();
    // Declares removal of a saved slot.
    Result<void> erase(SaveSlot slot);

private:
    ISaveStore&           m_store;
    const ContentCatalog& m_content;
    JSONSaveCodec         m_codec;
    SaveMapper            m_mapper;
};

#endif //PROJECTSKYLAKE_SAVE_SERVICE_H
