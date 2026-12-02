#ifndef PROJECTSKYLAKE_CAMP_SERVICE_H
#define PROJECTSKYLAKE_CAMP_SERVICE_H
#include "views.h"

class ServiceContext;

// Declares queries and commands for the player's camp and its buildings.
class CampService {
public:
    // Borrows the shared context used to access the active game state.
    explicit CampService(ServiceContext& context) : m_context(context) {};
    // Uses default destruction for the camp service.
    ~CampService() = default;
    // Returns camp data for display.
    CampView           view() const;
    // Requests a new building instance from a building definition.
    Result<BuildingID> construct(BuildingDefinitionID);
    // Requests an upgrade for an existing camp building.
    Result<void>       upgrade(BuildingID);

private:
    ServiceContext& m_context;
};

#endif //PROJECTSKYLAKE_CAMP_SERVICE_H
