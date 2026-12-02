#ifndef PROJECTSKYLAKE_MIGRATION_REGISTRY_H
#define PROJECTSKYLAKE_MIGRATION_REGISTRY_H
#include "save_migration.h"
#include "save_types.h"
#include "game/core/results.h"

#include <memory>
#include <vector>

// Owns registered migration steps and applies them in schema-version order.
class MigrationRegistry {
public:
    // Registers a migration step keyed by its source schema version.
    Result<void>         add(std::unique_ptr<SaveMigration>);
    // Applies registered steps until the document reaches the current schema.
    Result<SaveDocument> migrate_to_current(SaveDocument) const;

private:
    std::vector<std::unique_ptr<SaveMigration>> m_migrations;
};

#endif //PROJECTSKYLAKE_MIGRATION_REGISTRY_H
