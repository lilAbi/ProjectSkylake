#ifndef PROJECTSKYLAKE_RESOURCES_H
#define PROJECTSKYLAKE_RESOURCES_H

#include "game/core/ids.h"
#include "game/core/results.h"

#include <map>

// Maps resource IDs to quantities for balances, costs, and grants.
struct ResourceBundle {
    std::map<ResourceID, std::int64_t> m_amounts;
};

// All values >= 0.
using ResourceCost = ResourceBundle;

// Maps resource IDs to signed balance changes.
struct ResourceDelta {
    std::map<ResourceID, std::int64_t> m_amounts;
};

// Signed changes.
// Tracks resource balances and checks resource changes before committing them.
class ResourceWallet {
public:
    // Builds a wallet from validated starting balances.
    static Result<ResourceWallet> create_wallet(const ResourceBundle& balance);
    // Returns the current balance of the requested resource.
    std::int64_t                  get_balance_for_resource(const ResourceID& resource_id) const;
    // Returns a copy of the current balances.
    ResourceBundle                get_snapshot() const;
    // Checks IDs, amounts, and balances. The current implementation returns false even when they pass.
    bool                          can_afford(const ResourceCost& cost) const;
    // Validates the cost and requires a successful affordability check before deduction.
    Result<void>                  try_spend(const ResourceCost& cost);
    // Adds a validated resource bundle to the wallet.
    Result<void>                  grant(const ResourceBundle& resources);
    //ensures the wallet has valid resource ids and positive amounts
    // Rejects empty resource IDs and negative amounts.
    static Result<void>           validate_bundle(const ResourceBundle& resources);

private:
    std::map<ResourceID, std::int64_t> m_balances;
};

#endif //PROJECTSKYLAKE_RESOURCES_H
