#ifndef PROJECTSKYLAKE_SUMMONING_SERVICE_H
#define PROJECTSKYLAKE_SUMMONING_SERVICE_H

#include "requests.h"
#include "views.h"

struct ServiceContext;
class CharacterGenerator;

constexpr std::int32_t  maximum_summons_per_request = 10;
constexpr std::uint32_t generator_version = 1;

// Validates banner pulls, charges the wallet, and adds generated characters to the roster.
class SummoningService {
public:
    // Borrows the runtime context and character generator.
    SummoningService(ServiceContext& context, const CharacterGenerator& character_generator) : m_context(context), m_character_generator(character_generator) {};
    // Uses default destruction for the summoning service.
    ~SummoningService() = default;

    // Builds banner views with each banner's availability and cost.
    std::vector<BannerView> get_banners();
    // Attempts a banner pull and returns the generated characters and resources spent.
    Result<SummonResult>    summon(const SummonRequest& summon_request);

private:
    // Scales the per-pull resource cost by the requested pull count.
    Result<ResourceCost> calculate_total_banner_cost(const BannerDefinition& banner_definition, std::int32_t count, const ContentCatalog& content_catalog);
    // Checks the banner's unlock requirement against the current game state.
    bool                 is_banner_unlocked(const BannerDefinition& banner_definition, const GameState& game_state);

private:
    ServiceContext&           m_context;
    const CharacterGenerator& m_character_generator;
};

#endif //PROJECTSKYLAKE_SUMMONING_SERVICE_H
