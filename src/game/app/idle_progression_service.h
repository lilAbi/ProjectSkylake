#ifndef PROJECTSKYLAKE_IDLE_PROGRESSION_SERVICE_H
#define PROJECTSKYLAKE_IDLE_PROGRESSION_SERVICE_H

#include "views.h"

#include <chrono>

struct ServiceContext;

// Declares team assignments and time-based rewards for idle activities.
class IdleProgressionService {
public:
    // Borrows the shared context used to access the active game state.
    explicit IdleProgressionService(ServiceContext& context) : m_context(context) {};
    // Uses default destruction for the idle progression service.
    ~IdleProgressionService() = default;
    // Returns idle activity and assignment information for display.
    IdleView                 view() const;
    // Requests assigning a team to an idle activity.
    Result<IdleAssignmentID> assign(TeamID, IdleActivityID);
    // Requests removing an idle assignment.
    Result<void>             unassign(IdleAssignmentID);
    // Requests bringing idle progress up to the supplied time.
    Result<void>             reconcile(std::chrono::sys_seconds now);
    // Estimates claimable resources at the supplied time.
    Result<ResourceBundle>   preview(std::chrono::sys_seconds now) const;
    // Requests claiming accrued idle rewards and returns a receipt ID on success.
    Result<ReceiptID>        claim(std::chrono::sys_seconds now);

private:
    ServiceContext& m_context;
};

#endif //PROJECTSKYLAKE_IDLE_PROGRESSION_SERVICE_H
