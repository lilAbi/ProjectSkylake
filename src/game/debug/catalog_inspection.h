#ifndef PROJECTSKYLAKE_CATALOG_INSPECTION_H
#define PROJECTSKYLAKE_CATALOG_INSPECTION_H

#include "game/content/catalog.h"
#include "nlohmann/json.hpp"
#include "nlohmann/json_fwd.hpp"

#include <string_view>

namespace debug {

    enum class Catalog_kind : std::size_t {
        classes,
        traits,
        abilities,
        statuses,
        items,
        recipes,
        banners,
        resources,
        enemies,
        battlefields,
        objectives,
        encounters,
        regions,
        buildings,
        rewards,
        idle_activities
    };

    // Maps a catalog category to its display name and C++ type name.
    struct CatalogCategory {
        Catalog_kind      m_kind;
        std::string_view m_name;
        std::string_view m_cpp_type;
    };

    // IDs are unique within a registry, not necessarily across registry types.
    // Identifies a definition by its catalog category and ID.
    struct CatalogKey {
        Catalog_kind m_kind{};
        std::string m_id;
        // Compares instances using the declared field order.
        auto        operator<=>(const CatalogKey&) const = default;
    };

    // Describes where a definition refers to another catalog entry.
    struct CatalogReference {
        CatalogKey  m_target;
        std::string m_path;           // JSON pointer into the resolved definition.
        bool        m_on_key = false; // ResourceCost IDs occur as object keys.
    };

    // Describes an unlock identifier and where it appears in a definition.
    struct CatalogUnlock {
        std::string m_id;
        std::string m_path;
    };

    // Carries a definition's display data and references for the debug browser.
    struct CatalogEntry {
        CatalogKey                    m_key;
        std::string                   m_name; // Empty when the type has no name.
        nlohmann::ordered_json        m_fields;
        std::vector<CatalogReference> m_references;
        std::vector<CatalogUnlock>    m_unlocks;
    };

    // Identifies a source definition and the field where it refers to another entry.
    struct CatalogUse {
        CatalogKey  m_source;
        std::string m_path;
    };

    // Owns every value. No spans or pointers into GameRuntime survive configure().
    // Owns a debug projection of loaded definitions and their relationships.
    struct CatalogSnapshot {
        std::string                                   m_content_version;
        std::vector<CatalogEntry>                     m_entries;
        std::map<CatalogKey, std::size_t>             m_index;
        std::map<CatalogKey, std::vector<CatalogUse>> m_used_by;

        // Looks up an entry by category and definition ID.
        [[nodiscard]] const CatalogEntry* find(const CatalogKey& key) const;
    };

    [[nodiscard]] std::span<const CatalogCategory> catalog_categories() noexcept;
    [[nodiscard]] CatalogSnapshot                  inspect_catalog(const ContentCatalog& catalog);

}

#endif //PROJECTSKYLAKE_CATALOG_INSPECTION_H
