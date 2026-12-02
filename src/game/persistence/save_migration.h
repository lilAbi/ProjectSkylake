#ifndef PROJECTSKYLAKE_SAVE_MIGRATION_H
#define PROJECTSKYLAKE_SAVE_MIGRATION_H
#include "save_types.h"
#include "game/core/results.h"

// Defines a transformation between two save schema versions.
class SaveMigration {
public:
    // Allows destruction through the base interface.
    virtual ~SaveMigration() = default;
    // Returns the schema version accepted by the migration.
    virtual std::uint32_t from_version() const = 0;
    // Returns the schema version produced by the migration.
    virtual std::uint32_t to_version() const = 0;
    // Transforms a save document to the destination schema.
    virtual Result<SaveDocument> migrate(const SaveDocument&) const = 0;
};

#endif //PROJECTSKYLAKE_SAVE_MIGRATION_H
