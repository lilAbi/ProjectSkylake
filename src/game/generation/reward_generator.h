#ifndef PROJECTSKYLAKE_REWARD_GENERATOR_H
#define PROJECTSKYLAKE_REWARD_GENERATOR_H

#include "game/core/results.h"
#include "game/economy/rewards.h"

class ContentCatalog;
class IRandomStream;
struct BattleResult;

// Declares reward generation from reward tables and battle results.
class RewardGenerator {
public:
    // Computes a reward bundle using content, the battle result, and a random stream.
    Result<RewardBundle> generate(const BattleResult&, const ContentCatalog&, IRandomStream&) const;
};

#endif //PROJECTSKYLAKE_REWARD_GENERATOR_H
