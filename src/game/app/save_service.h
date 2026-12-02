#ifndef PROJECTSKYLAKE_SAVE_SERVICE_H
#define PROJECTSKYLAKE_SAVE_SERVICE_H

#include "game/core/results.h"
#include "game/persistence/save_types.h"

class ContentCatalog;
class IClock;
struct GameState;
class ISaveCodec;
class ISaveStore;
class MigrationRegistry;
class SaveMapper;

// Declares the application-level save, load, listing, and deletion operations.
class SaveService {
public:
    //SaveService(ISaveStore&, const ISaveCodec&, const MigrationRegistry&, const SaveMapper&, const ContentCatalog&, const IClock&);
    // Uses default initialization for the save service.
    SaveService() = default;
    // Uses default destruction for the save service.
    ~SaveService() = default;
    // Declares writing the supplied game state to a slot.
    Result<void>                      save(SaveSlot, const GameState&);
    // Declares reading a slot into a candidate state for the caller to activate.
    Result<LoadCandidate>             load_candidate(SaveSlot) const;
    // Declares listing save slots and their metadata.
    Result<std::vector<SaveSlotInfo>> slots() const;
    // Declares removal of a saved slot.
    Result<void>                      erase(SaveSlot);
private:
    ISaveStore* m_store = nullptr; // Borrowed; must outlive this service.
    const ContentCatalog* m_content = nullptr;
    //JSONSaveCodec m_codec;
    //SaveMapper m_mapper;
};

#endif //PROJECTSKYLAKE_SAVE_SERVICE_H
