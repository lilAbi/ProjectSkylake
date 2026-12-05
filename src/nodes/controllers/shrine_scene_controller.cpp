#include "shrine_scene_controller.h"

#include "game/app/game_runtime.h"
#include "godot_cpp/classes/label.hpp"
#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/engine.hpp"
#include "util/godot_bindings.hpp"

void ShrineSceneController::_bind_methods() {
    // Bind Godot-facing methods, properties, and signals here.
    core::add_signal<ShrineSceneController>(godot::MethodInfo(core::labels::signal::ShrineSceneController::camp_ui_scene_requested));
}

void ShrineSceneController::get_godot_objects() {
    m_back_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Shrine::BackButton));
    m_summon_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Shrine::SummonButton));
    m_multi_summon_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Shrine::MultiSummonButton));
    m_save_button = core::gdcast<godot::Button>(this->get_node_or_null(core::labels::node::Shrine::SaveButton));
    m_currency_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::CurrencyLabel));
    m_roster_count_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::RosterCountLabel));
    m_stage_title_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::StageTitleLabel));
    m_character_preview = core::gdcast<godot::TextureRect>(this->get_node_or_null(core::labels::node::Shrine::CharacterPreview));
    m_preview_place_holder_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::PreviewPlaceholder));
    m_stage_subtitle_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::StageSubtitleLabel));
    m_character_name_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::CharacterNameLabel));
    m_character_class_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::CharacterClassLabel));
    m_vitality_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::VitalityValue));
    m_strength_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::StrengthValue));
    m_defense_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::DefenseValue));
    m_agility_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::AgilityValue));
    m_intelligence_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::IntelligenceValue));
    m_speed_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::SpeedValue));
    m_trait_name_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::TraitNameLabel));
    m_trait_description_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::TraitDescriptionLabel));
    m_drawback_name_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::DrawbackNameLabel));
    m_drawback_description_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::DrawbackDescriptionLabel));
    m_growth_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::GrowthLabel));
    m_cost_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::CostLabel));
    m_status_message_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::StatusMessageLabel));
}

void ShrineSceneController::bind_signals() {
    core::connect_signal(m_back_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &ShrineSceneController::on_back_button_pressed));
    core::connect_signal(m_summon_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &ShrineSceneController::on_summon_button_pressed));
    core::connect_signal(m_multi_summon_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &ShrineSceneController::on_multi_summon_button_pressed));
    core::connect_signal(m_save_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &ShrineSceneController::on_save_button_pressed));
}

void ShrineSceneController::_ready() {
    // Initialize scene-dependent state here.
    if (core::Engine::is_editor_active())
        return;
    //grab references to godot objects within the scene
    this->get_godot_objects();
    //bind respective signals to callback functions
    this->bind_signals();
    if (!m_runtime /* || !m_runtime->has_profile() */) {
        if (m_status_message_label)
            m_status_message_label->set_text("Create or load a profile first.");
        if (m_summon_button)
            m_summon_button->set_disabled(true);
        if (m_multi_summon_button)
            m_multi_summon_button->set_disabled(true);
        if (m_save_button)
            m_save_button->set_disabled(true);
        return;
    }
    const auto banners = m_summoning_service->get_banners();
    const auto selected = std::ranges::find_if(
        banners,
        [](const BannerView& banner) {
            return banner.m_unlocked;
        }
    );
    if (selected != banners.end()) {
        m_banner = selected->m_id;
    }
    m_roster_subscription = m_runtime->get_event_bus().subscribe<RosterChanged>(
        [this](const RosterChanged&) {
            refresh();
        }
    );
    this->refresh();
}

void ShrineSceneController::_process(double delta) {
    if (!core::Engine::is_editor_active() && m_runtime) {
        this->refresh();
    }
}

void ShrineSceneController::_exit_tree() {
    m_roster_subscription.disconnect();
}

void ShrineSceneController::configure(GameRuntime& runtime) {
    m_runtime = &runtime;
    m_summoning_service = &runtime.get_summoning_service();
    m_roster_service = &runtime.get_roster_service();
}

void ShrineSceneController::on_back_button_pressed() {
    m_logger->print("[ShrineSceneController] {}() called", __FUNCTION__);
    this->emit_signal(core::labels::signal::ShrineSceneController::camp_ui_scene_requested);
}

void ShrineSceneController::on_summon_button_pressed() {
    m_logger->print("[ShrineSceneController] {}() called", __FUNCTION__);
    this->pull(1);
}

void ShrineSceneController::on_multi_summon_button_pressed() {
    m_logger->print("[ShrineSceneController] {}() called", __FUNCTION__);
    this->pull(10);
}

void ShrineSceneController::on_save_button_pressed() {
}

void ShrineSceneController::pull(std::int32_t count) {
    auto result = m_summoning_service->summon(SummonRequest{m_banner, count});
    if (const auto* error = std::get_if<Error>(&result)) {
        if (m_status_message_label) {
            m_status_message_label->set_text(static_cast<godot::String>(core::GodotStringConverter{std::string{error->m_message}}));
        }
        refresh();
        return;
    }
    const auto& committed = std::get<SummonResult>(result);
    if (!committed.m_characters.empty()) {
        m_last_character = committed.m_characters.back();
    }
    std::string message = "Added " + std::to_string(committed.m_characters.size()) + " character(s) to your roster.";
    auto        saved = m_runtime->save_profile();
    if (const auto* error = std::get_if<Error>(&saved)) {
        message += " Save failed: " + error->m_message + " Use Save Game to retry.";
    } else {
        message += " Game saved.";
    }
    if (m_status_message_label) {
        m_status_message_label->set_text(static_cast<godot::String>(core::GodotStringConverter{std::string{message}}));
    }
    // A successful Result means ownership committed. Retry saving separately.
    refresh();
}

void ShrineSceneController::refresh() {
    const auto& content_catalog = m_runtime->get_content_catalog();
    const auto [current_characters, current_teams] = m_roster_service->get_view();
    //m_displayed_revision = roster.m_revision;
    if (m_roster_count_label) {
        m_roster_count_label->set_text(static_cast<godot::String>(core::GodotStringConverter{std::to_string(current_characters.size())}));
    }
    const auto& wallet = m_runtime->get_game_state().m_wallet;
    if (m_currency_label) {
        m_currency_label->set_text(static_cast<godot::String>(core::GodotStringConverter{this->resource_cost_text(wallet.get_snapshot(), content_catalog)}));
    }
    const auto* banner = content_catalog.find(m_banner);
    const bool is_banner_unlocked = banner && std::ranges::all_of(
        banner->m_required_unlocks,
        [this](const UnlockID& id) {
            return m_runtime->get_game_state().m_progression.m_unlocks.contains(id);
        }
    );
    bool affordable_ten = false;
    if (banner) {
        auto ten = banner->m_cost_per_summon;
        bool representable = true;
        for (auto& [id, amount] : ten.m_amounts) {
            (void)id;
            if (amount < 0 || amount > std::numeric_limits<std::int64_t>::max() / 10) {
                representable = false;
                break;
            }
            amount *= 10;
        }
        affordable_ten = representable && wallet.can_afford(ten);
        if (m_cost_label) {
            m_cost_label->set_text(
                "x1: " +
                static_cast<godot::String>(core::GodotStringConverter{this->resource_cost_text(banner->m_cost_per_summon, content_catalog)}) +
                " | x10: " +
                (representable ? static_cast<godot::String>(core::GodotStringConverter{this->resource_cost_text(ten, content_catalog)}) : "unavailable")
            );
        }
    }
    if (m_summon_button) {
        m_summon_button->set_disabled(!is_banner_unlocked || !banner || !wallet.can_afford(banner->m_cost_per_summon));
    }
    if (m_multi_summon_button) {
        m_multi_summon_button->set_disabled(!is_banner_unlocked || !affordable_ten);
    }
    if (!m_last_character) {
        return;
    }
    const auto  character_view_result = m_roster_service->get_detailed_character_view(*m_last_character);
    const auto* character_details = std::get_if<CharacterDetailsView>(&character_view_result);
    if (!character_details) {
        m_last_character.reset();
        return;
    }
    if (m_character_name_label) {
        m_character_name_label->set_text(static_cast<godot::String>(core::GodotStringConverter{character_details->m_summary.m_display_name + " #" + std::to_string(character_details->m_summary.m_id.m_value)}));
    }
    if (m_character_class_label) {
        const auto* class_definition = content_catalog.find(character_details->m_summary.m_class_id);
        m_character_name_label->set_text(static_cast<godot::String>(core::GodotStringConverter{std::string{class_definition ? class_definition->m_name : character_details->m_summary.m_class_id.m_value}}));
    }

    std::pair<godot::Label*, Stat_type> labels[]{
        {m_vitality_label, Stat_type::vitality},
        {m_strength_label, Stat_type::strength},
        {m_defense_label, Stat_type::defense},
        {m_agility_label, Stat_type::agility},
        {m_intelligence_label, Stat_type::intelligence},
        {m_speed_label, Stat_type::speed}
    };
    for (const auto& [label, stat] : labels) {
        if (label) {
            label->set_text(static_cast<godot::String>(core::GodotStringConverter{std::to_string(character_details->m_stats.get(stat))}));
        }
    }
    std::string traits;
    for (const auto& id : character_details->m_traits) {
        if (!traits.empty()) {
            traits += ", ";
        }
        const auto* definition = content_catalog.find(id);
        traits += definition ? definition->m_name : id.m_value;
    }
    if (m_trait_name_label) {
        m_trait_name_label->set_text(static_cast<godot::String>(core::GodotStringConverter{traits.empty() ? "None" : traits}));
    }
    if (m_preview_place_holder_label) {
        m_preview_place_holder_label->set_text(static_cast<godot::String>(core::GodotStringConverter{std::string{character_details->m_summary.m_display_name}}));
    }
}

std::string ShrineSceneController::resource_cost_text(const ResourceBundle& resources, const ContentCatalog& content_catalog) {
    std::string buffer;
    for (const auto& [resource_id, count] : resources.m_amounts) {
        if (!buffer.empty()) {
            buffer += ", ";
        }
        const auto* resource_definition = content_catalog.find(resource_id);
        buffer += std::to_string(count) + " " + (resource_definition ? resource_definition->m_name : resource_id.m_value);
    }
    return buffer.empty() ? "0" : buffer;
}