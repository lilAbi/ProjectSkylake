#ifndef PROJECTSKYLAKE_BATTLE_SESSION_H
#define PROJECTSKYLAKE_BATTLE_SESSION_H

#include "battle_results.h"
#include "battle_snapshot.h"
#include "commands.h"
#include "game/core/random.h"
#include "game/core/results.h"

#include <memory>

class ContentCatalog;

// Declares the state and command interface for one battle simulation.
class BattleSession {
public:
    // Creates a session from its starting battle state and dependencies.
    static Result<std::unique_ptr<BattleSession>> create(BattleSnapshot, const ContentCatalog&, std::unique_ptr<IRandomStream>);
    // Destroys the session and its owned implementation.
    ~BattleSession();
    // Borrows the session's current battle state.
    const BattleState&          state() const;
    // Submits a command and returns the resulting battle events and state information.
    Result<BattleCommandResult> execute(const BattleCommand&, Revision expected);
    // Reports whether the session has reached an outcome.
    bool                        finished() const;
    // Returns the completed battle result when available.
    std::optional<BattleResult> result() const;

private:
    // Restricts direct construction to the session factory.
    BattleSession();
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

#endif //PROJECTSKYLAKE_BATTLE_SESSION_H
