#include "resources.h"
#include "game/core/report_error.h"

#include <limits>

Result<ResourceWallet> ResourceWallet::create_wallet(const ResourceBundle& balance) {
    const auto result = ResourceWallet::validate_bundle(balance);
    if (const auto* error = std::get_if<Error>(&result); error) {
        return *error;
    }
    ResourceWallet wallet;
    wallet.m_balances = balance.m_amounts;
    return wallet;
}

std::int64_t ResourceWallet::get_balance_for_resource(const ResourceID& resource_id) const {
    const auto resource_iter = m_balances.find(resource_id);
    return resource_iter == m_balances.end() ? 0 : resource_iter->second;
}

ResourceBundle ResourceWallet::get_snapshot() const {
    return ResourceBundle{m_balances};
}

bool ResourceWallet::can_afford(const ResourceCost& cost) const {
    for (const auto& [resource_id, amount] : cost.m_amounts) {
        if (resource_id.m_value.empty() || amount < 0 || this->get_balance_for_resource(resource_id) < amount) {
            return false;
        }
    }
    return true;
}

Result<void> ResourceWallet::try_spend(const ResourceCost& cost) {
    const auto result = ResourceWallet::validate_bundle(cost);
    if (const auto* error = std::get_if<Error>(&result); error) {
        return *error;
    }
    if (!this->can_afford(cost)) {
        return report_error(Error_code::insufficient_resources, "Not enough resources.");
    }
    //perform the purchase
    for (const auto& [resource_id, amount] : cost.m_amounts) {
        if (amount != 0) {
            m_balances.find(resource_id)->second -= amount;
        }
    }
    return std::monostate{};
}

Result<void> ResourceWallet::grant(const ResourceBundle& resources) {
    const auto result = ResourceWallet::validate_bundle(resources);
    if (const auto* error = std::get_if<Error>(&result); error) {
        return *error;
    }
    auto balances_copy = m_balances;
    for (const auto& [resource_id, amount] : resources.m_amounts) {
        auto& current = balances_copy[resource_id];
        if (amount > std::numeric_limits<std::int64_t>::max() - current) {
            return report_error(Error_code::overflow, "Resource balance would overflow.");
        }
        current += amount;
    }
    //commit
    m_balances.swap(balances_copy);
    return std::monostate{};
}

Result<void> ResourceWallet::validate_bundle(const ResourceBundle& resources) {
    for (const auto& [resource_id, amount] : resources.m_amounts) {
        if (resource_id.m_value.empty() || amount < 0) {
            return report_error(Error_code::invalid_argument, "Resource IDs must be nonempty and amounts nonnegative.");
        }
    }
    return std::monostate{};
}