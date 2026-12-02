#ifndef PROJECTSKYLAKE_CRAFTING_SERVICE_H
#define PROJECTSKYLAKE_CRAFTING_SERVICE_H

#include "requests.h"
#include "views.h"
#include "game/core/results.h"

#include <vector>

struct ServiceContext;
class ItemGenerator;
struct CraftRequest;

// Declares recipe browsing, item crafting, and item upgrades.
class CraftingService {
public:
    // Borrows the game context and the item generator.
    CraftingService(ServiceContext& context, const ItemGenerator& item_generator) : m_context(context), m_item_generator(item_generator) {};
    // Uses default destruction for the crafting service.
    ~CraftingService() = default;
    // Returns recipe information for the crafting UI.
    std::vector<RecipeView> recipes() const;
    // Requests crafting according to the supplied recipe and quantity.
    Result<CraftResult>     craft(const CraftRequest&);
    // Requests an upgrade for an existing item.
    Result<void>            upgrade(ItemID);

private:
    const ServiceContext& m_context;
    const ItemGenerator&  m_item_generator;
};

#endif //PROJECTSKYLAKE_CRAFTING_SERVICE_H
