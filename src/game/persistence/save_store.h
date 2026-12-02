#ifndef PROJECTSKYLAKE_SAVE_STORE_H
#define PROJECTSKYLAKE_SAVE_STORE_H

#include "game/core/results.h"
#include "game/core/types.h"

#include <span>
#include <vector>

// Defines byte-level save storage operations addressed by slot.
class ISaveStore {
public:
    // Allows destruction through the base interface.
    virtual ~ISaveStore() = default;
    // Reads the byte buffer stored in the specified slot.
    virtual Result<std::vector<std::byte>> read(SaveSlot) = 0;
    // Writes the supplied bytes and replaces the previous value of the slot.
    virtual Result<void>                   write_replace(SaveSlot, std::span<const std::byte>) = 0;
    // Removes the saved bytes for the specified slot.
    virtual Result<void>                   erase(SaveSlot) = 0;
    // Lists the slots present in the save store.
    virtual Result<std::vector<SaveSlot>>  list() const = 0;
};

#endif //PROJECTSKYLAKE_SAVE_STORE_H
