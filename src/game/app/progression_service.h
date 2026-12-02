#ifndef PROJECTSKYLAKE_PROGRESSION_SERVICE_H
#define PROJECTSKYLAKE_PROGRESSION_SERVICE_H

#include "views.h"

struct ServiceContext;

// Declares progression queries and access checks for floors and regions.
class ProgressionService {
public:
    // Borrows the shared context used to access the active game state.
    explicit ProgressionService(ServiceContext& context) : m_context(context) {};
    // Uses default destruction for the progression service.
    ~ProgressionService() = default;
    // Returns progression data for display.
    ProgressionView view() const;
    // Checks whether progression permits entry to the specified floor and region.
    Result<void>    can_enter(FloorNumber, const RegionID&) const;

private:
    ServiceContext& m_context;
};

#endif //PROJECTSKYLAKE_PROGRESSION_SERVICE_H
