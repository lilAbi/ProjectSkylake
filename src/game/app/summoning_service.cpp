#include "summoning_service.h"
#include "game/core/report_error.h"
#include "util/console.hpp"

#include "game/content/catalog.h"
#include "game/core/random.h"
#include "game/generation/character_generation.h"
#include "game/roster/repositories.h"

std::vector<BannerView> SummoningService::get_banners() {
    std::vector<BannerView> banner_views;
    const auto              banner_definitions = m_context.m_content_catalog.banners();
    banner_views.reserve(banner_definitions.size());
    for (const auto& banner_definition : banner_definitions) {
        const auto  total_summon_cost_result = this->calculate_total_banner_cost(banner_definition, 1, m_context.m_content_catalog);
        const auto* total_summon_cost = std::get_if<ResourceCost>(&total_summon_cost_result);
        const auto ten_result = this->calculate_total_banner_cost(banner_definition, 10, m_context.m_content_catalog);
        const auto* ten_cost = std::get_if<ResourceCost>(&ten_result);
        banner_views.push_back(
            BannerView{
                .m_id = banner_definition.m_id,
                .m_cost_per_summon = banner_definition.m_cost_per_summon,
                .m_affordable = total_summon_cost && m_context.m_game_state.m_wallet.can_afford(*total_summon_cost),
                .m_unlocked = this->is_banner_unlocked(banner_definition, m_context.m_game_state),
                .m_cost_for_ten = ten_cost ? std::optional<ResourceCost>{*ten_cost} : std::nullopt,
                .m_affordable_ten = ten_cost && m_context.m_game_state.m_wallet.can_afford(*ten_cost)
            }
        );
    }
    return banner_views;
}

Result<SummonResult> SummoningService::summon(const SummonRequest& summon_request) {
    constexpr auto maximum = std::numeric_limits<std::int64_t>::max();
    const auto result = check_service_mutation(m_context);
    if (const auto* error = std::get_if<Error>(&result); error) {
        return *error;
    }
    if (summon_request.m_count < 1 || summon_request.m_count > maximum_summons_per_request) {
        return report_error(Error_code::invalid_argument, "Summon count must be between 1 and 10.");
    }
    auto&       game_state = m_context.m_game_state;
    const auto& content_catalog = m_context.m_content_catalog;
    const auto* banner_definition = content_catalog.find(summon_request.m_banner);
    if (!banner_definition) {
        return report_error(Error_code::not_found, "The requested banner is not found.");
    }
    if (!this->is_banner_unlocked(*banner_definition, game_state)) {
        return report_error(Error_code::locked, "This banner is locked.");
    }
    if (banner_definition->m_allowed_classes.empty()) {
        return report_error(Error_code::invalid_content, "Summoning requires classes.");
    }
    for (const auto& class_id : banner_definition->m_allowed_classes) {
        if (!content_catalog.find(class_id)) {
            return report_error(Error_code::invalid_content, "A banner references a missing class.");
        }
    }
    const auto total_summon_cost_result = this->calculate_total_banner_cost(*banner_definition, summon_request.m_count, content_catalog);
    if (const auto* error = std::get_if<Error>(&total_summon_cost_result)) {
        return *error;
    }
    const auto* total_summon_cost = std::get_if<ResourceCost>(&total_summon_cost_result);
    if (!game_state.m_wallet.can_afford(*total_summon_cost)) {
        return report_error(Error_code::insufficient_resources, "Not enough resources to summon.");
    }
    const auto next_character_id = game_state.m_identities.m_next_character;
    if (next_character_id < 1 || m_context.m_revision.m_value < 0) {
        return report_error(Error_code::invalid_phase, "Character identities or state revision is invalid.");
    }
    //make sure the next id is valid
    if (next_character_id > maximum - summon_request.m_count || m_context.m_revision.m_value == maximum) {
        return report_error(Error_code::overflow, "Character identities or state revision would overflow.");
    }
    for (std::int32_t i = 0; i < summon_request.m_count; ++i) {
        if (game_state.m_roster.m_characters.contains(CharacterID{next_character_id + i})) {
            return report_error(Error_code::invalid_phase, "The next character identity is already in use.");
        }
    }
    //make a copy of the current state
    auto wallet_state_copy = game_state.m_wallet;
    //attempt to spend and check for errors
    auto spend_result = wallet_state_copy.try_spend(*total_summon_cost);
    if (const auto* error = std::get_if<Error>(&spend_result)) {
        return *error;
    }
    //make a copy of the roster
    auto                     roster_state_copy = game_state.m_roster;
    std::vector<CharacterID> summoned_character_ids;
    summoned_character_ids.reserve(static_cast<std::size_t>(summon_request.m_count));
    CharacterGenerationRequest request{
        .m_allowed_classes = banner_definition->m_allowed_classes,
        .m_tier = 1,
        .m_metadata = GenerationMetadata{
            .m_seed = game_state.m_profile.m_master_seed,
            .m_generator_version = generator_version,
            .m_content_version = content_catalog.content_version()
        }
    };
    //perform the summons
    for (std::int32_t i = 0; i < summon_request.m_count; ++i) {
        const CharacterID new_character_id{next_character_id + i};
        auto character_rng_stream_result = m_context.m_rng.make_stream(
            game_state.m_profile.m_master_seed,
            StreamKey{
                .m_domain = "summon.character",
                .m_instance = static_cast<std::uint64_t>(new_character_id.m_value),
                .m_algorithm_version = generator_version
            }
        );
        if (const auto* error = std::get_if<Error>(&character_rng_stream_result)) {
            return *error;
        }
        auto skills_rng_stream_result = m_context.m_rng.make_stream(
            game_state.m_profile.m_master_seed,
            StreamKey{
                .m_domain = "summon.skill_tree",
                .m_instance = static_cast<std::uint64_t>(new_character_id.m_value),
                .m_algorithm_version = generator_version
            }
        );
        if (const auto* error = std::get_if<Error>(&skills_rng_stream_result)) {
            return *error;
        }
        auto& character_rng_stream = std::get<std::unique_ptr<IRandomStream>>(character_rng_stream_result);
        auto& skill_rng_stream = std::get<std::unique_ptr<IRandomStream>>(skills_rng_stream_result);
        if (!character_rng_stream || !skill_rng_stream) {
            return report_error(Error_code::not_configured, "The random stream factory returned an empty stream.");
        }
        // generate summon
        auto summoned_resulted = m_character_generator.generate(request, *character_rng_stream, *skill_rng_stream);
        if (const auto* error = std::get_if<Error>(&summoned_resulted)) {
            return *error;
        }
        auto& summoned_character = std::get<GeneratedCharacter>(summoned_resulted);
        // test if summoned character is allowed with respect to the current banner
        if (std::ranges::find(banner_definition->m_allowed_classes, summoned_character.m_class_id) == banner_definition->m_allowed_classes.end()) {
            return report_error(Error_code::invalid_content, "The generator returned a class outside this banner.");
        }
        CharacterInstance new_character_instance{
            .m_id = new_character_id,
            .m_generated = std::move(summoned_character),
            .m_progression = {},
            .m_equipment = {}
        };
        // unlock nodes
        for (const auto& node : new_character_instance.m_generated.m_skill_tree.m_nodes) {
            if (node.m_point_cost == 0 && node.m_prerequisites.empty()) {
                new_character_instance.m_progression.m_skills.m_unlocked.insert(node.m_id);
            }
        }
        auto insert_result = RosterRepository{roster_state_copy}.insert(std::move(new_character_instance));
        if (const auto* error = std::get_if<Error>(&insert_result)) {
            return *error;
        }
        summoned_character_ids.push_back(new_character_id);
    }
    // mark next revision
    const Revision next_revision{m_context.m_revision.m_value + 1};
    // prepare payloads
    CharactersSummoned notification{
        .m_banner = banner_definition->m_id,
        .m_characters = summoned_character_ids,
        .m_spent = *total_summon_cost,
        .m_revision = next_revision
    };
    SummonResult summon_result{
        .m_characters = std::move(summoned_character_ids),
        .m_spent = *total_summon_cost,
        .m_revision = next_revision,
        .m_notification_queued = false
    };
    // commit changes
    std::swap(game_state.m_wallet, wallet_state_copy);
    game_state.m_roster.m_characters.swap(roster_state_copy.m_characters);
    game_state.m_identities.m_next_character = next_character_id + summon_request.m_count;
    m_context.m_revision = next_revision;
    try {
        summon_result.m_notification_queued = m_context.m_events.post(std::move(notification)) == Post_result::posted;
    } catch (...) {
        summon_result.m_notification_queued = false;
    }

    if (!summon_result.m_notification_queued) {
        try { Logger::get()->warn("[EventBus] CharactersSummoned notification could not be queued."); } catch (...) {}
    }
    if (!notify_on_roster_changed(m_context)) {
        summon_result.m_notification_queued = false;
    }
    return summon_result;
}

Result<ResourceCost> SummoningService::calculate_total_banner_cost(const BannerDefinition& banner_definition, const std::int32_t count, const ContentCatalog& content_catalog) {
    if (count < 1 || count > maximum_summons_per_request) {
        return report_error(Error_code::invalid_argument, "Invalid pull count.");
    }
    ResourceCost   total_resource_cost;
    constexpr auto maximum = std::numeric_limits<std::int64_t>::max();
    for (const auto& [resource_id, amount] : banner_definition.m_cost_per_summon.m_amounts) {
        if (amount < 0 || !content_catalog.find(resource_id)) {
            return report_error(Error_code::invalid_argument, "Summon cost must use known resources and non-negative amounts.");
        }
        if (amount > (maximum / count)) {
            return report_error(Error_code::invalid_content, "Total summon cost would overflow.");
        }
        total_resource_cost.m_amounts.emplace(resource_id, amount * count);
    }
    return total_resource_cost;
}

bool SummoningService::is_banner_unlocked(const BannerDefinition& banner_definition, const GameState& game_state) {
    return banner_definition.m_required_unlocks.empty() || std::ranges::any_of(
        banner_definition.m_required_unlocks,
        [&game_state](const UnlockID& unlock_id) {
            return game_state.m_progression.m_unlocks.contains(unlock_id);
        }
    );
}