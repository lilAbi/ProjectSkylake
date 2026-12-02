#ifndef PROJECTSKYLAKE_EQUIPMENT_SERVICE_H
#define PROJECTSKYLAKE_EQUIPMENT_SERVICE_H

#include "views.h"
#include "game/core/results.h"

struct ServiceContext;

// Declares inventory queries and character equipment changes.
class EquipmentService {
public:
    // Borrows the shared context used to access the active game state.
    explicit EquipmentService(ServiceContext& context) : m_context(context) {};
    // Uses default destruction for the equipment service.
    ~EquipmentService() = default;
    // Returns inventory data for display.
    InventoryView inventory() const;
    // Requests equipping an item in a character's specified slot.
    Result<void> equip(CharacterID, ItemID, Equipment_slot);
    // Requests clearing a character's specified equipment slot.
    Result<void> unequip(CharacterID, Equipment_slot);
private:
    ServiceContext& m_context;
};

#endif //PROJECTSKYLAKE_EQUIPMENT_SERVICE_H
