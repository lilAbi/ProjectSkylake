#ifndef PROJECTSKYLAKE_CATALOG_H
#define PROJECTSKYLAKE_CATALOG_H

#include "catalog_data.h"
#include "definition_registry.h"
#include "definitions.h"
#include "game/core/ids.h"
#include "game/core/results.h"

#include <span>
#include <string>

// Owns validated definition registries and provides read-only iteration and typed ID lookup.
class ContentCatalog {
public:
    // A valid empty catalog is used while GameRuntime is being constructed.
    // Constructs an empty catalog for runtime startup.
    ContentCatalog() = default;
    // Returns the version declared by the loaded game content.
    [[nodiscard]] const std::string&                        content_version() const noexcept;
    // Borrows a read-only view of all character classes in the catalog.
    [[nodiscard]] std::span<const CharacterClassDefinition> classes() const noexcept;
    // Borrows a read-only view of all traits in the catalog.
    [[nodiscard]] std::span<const TraitDefinition>          traits() const noexcept;
    // Borrows a read-only view of all abilities in the catalog.
    [[nodiscard]] std::span<const AbilityDefinition>        abilities() const noexcept;
    // Borrows a read-only view of all statuses in the catalog.
    [[nodiscard]] std::span<const StatusDefinition>         statuses() const noexcept;
    // Borrows a read-only view of all items in the catalog.
    [[nodiscard]] std::span<const ItemDefinition>           items() const noexcept;
    // Borrows a read-only view of all recipes in the catalog.
    [[nodiscard]] std::span<const RecipeDefinition>         recipes() const noexcept;
    // Borrows a read-only view of all banners in the catalog.
    [[nodiscard]] std::span<const BannerDefinition>         banners() const noexcept;
    // Borrows a read-only view of all resources in the catalog.
    [[nodiscard]] std::span<const ResourceDefinition>       resources() const noexcept;
    // Borrows a read-only view of all enemies in the catalog.
    [[nodiscard]] std::span<const EnemyDefinition>          enemies() const noexcept;
    // Borrows a read-only view of all battlefields in the catalog.
    [[nodiscard]] std::span<const BattlefieldTemplate>      battlefields() const noexcept;
    // Borrows a read-only view of all objectives in the catalog.
    [[nodiscard]] std::span<const ObjectiveDefinition>      objectives() const noexcept;
    // Borrows a read-only view of all encounters in the catalog.
    [[nodiscard]] std::span<const EncounterDefinition>      encounters() const noexcept;
    // Borrows a read-only view of all regions in the catalog.
    [[nodiscard]] std::span<const RegionDefinition>         regions() const noexcept;
    // Borrows a read-only view of all camp buildings in the catalog.
    [[nodiscard]] std::span<const CampBuildingDefinition>   buildings() const noexcept;
    // Borrows a read-only view of all reward tables in the catalog.
    [[nodiscard]] std::span<const RewardTableDefinition>    rewards() const noexcept;
    // Borrows a read-only view of all idle activities in the catalog.
    [[nodiscard]] std::span<const IdleActivityDefinition>   idle_activities() const noexcept;
    // Looks up the character class definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const CharacterClassDefinition*           find(const ClassID& id) const;
    // Looks up the trait definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const TraitDefinition*                    find(const TraitID& id) const;
    // Looks up the ability definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const AbilityDefinition*                  find(const AbilityID& id) const;
    // Looks up the status definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const StatusDefinition*                   find(const StatusID& id) const;
    // Looks up the item definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const ItemDefinition*                     find(const ItemDefinitionID& id) const;
    // Looks up the recipe definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const RecipeDefinition*                   find(const RecipeID& id) const;
    // Looks up the banner definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const BannerDefinition*                   find(const BannerID& id) const;
    // Looks up the resource definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const ResourceDefinition*                 find(const ResourceID& id) const;
    // Looks up the enemy definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const EnemyDefinition*                    find(const EnemyID& id) const;
    // Looks up the battlefield template by ID and returns nullptr if it is absent.
    [[nodiscard]] const BattlefieldTemplate*                find(const BattlefieldID& id) const;
    // Looks up the objective definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const ObjectiveDefinition*                find(const ObjectiveID& id) const;
    // Looks up the encounter definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const EncounterDefinition*                find(const EncounterID& id) const;
    // Looks up the region definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const RegionDefinition*                   find(const RegionID& id) const;
    // Looks up the camp building definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const CampBuildingDefinition*             find(const BuildingDefinitionID& id) const;
    // Looks up the reward table definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const RewardTableDefinition*              find(const RewardTableID& id) const;
    // Looks up the idle activity definition by ID and returns nullptr if it is absent.
    [[nodiscard]] const IdleActivityDefinition*             find(const IdleActivityID& id) const;
    // Builds definition registries from loaded data and validates their cross-references.
    [[nodiscard]] static Result<ContentCatalog>             build(CatalogData data);
    // Validates definition contents and references between registries.
    [[nodiscard]] Result<void>                              validate() const;

private:
    std::string                                  m_content_version;
    DefinitionRegistry<CharacterClassDefinition> m_classes;
    DefinitionRegistry<TraitDefinition>          m_traits;
    DefinitionRegistry<AbilityDefinition>        m_abilities;
    DefinitionRegistry<StatusDefinition>         m_statuses;
    DefinitionRegistry<ItemDefinition>           m_items;
    DefinitionRegistry<RecipeDefinition>         m_recipes;
    DefinitionRegistry<BannerDefinition>         m_banners;
    DefinitionRegistry<ResourceDefinition>       m_resources;
    DefinitionRegistry<EnemyDefinition>          m_enemies;
    DefinitionRegistry<BattlefieldTemplate>      m_battlefields;
    DefinitionRegistry<ObjectiveDefinition>      m_objectives;
    DefinitionRegistry<EncounterDefinition>      m_encounters;
    DefinitionRegistry<RegionDefinition>         m_regions;
    DefinitionRegistry<CampBuildingDefinition>   m_buildings;
    DefinitionRegistry<RewardTableDefinition>    m_rewards;
    DefinitionRegistry<IdleActivityDefinition>   m_idle_activities;
};

#endif //PROJECTSKYLAKE_CATALOG_H
