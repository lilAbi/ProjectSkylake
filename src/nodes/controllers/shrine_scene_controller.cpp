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
    m_spirit_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::SpiritValue));
    m_luck_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::LuckValue));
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
    if (!m_runtime || !m_runtime->has_profile()) {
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
    m_summoning_service = &runtime.get_summoning_service();
    m_roster_service = &runtime.get_roster_service();
}

void ShrineSceneController::on_back_button_pressed() {
    m_logger->print("[ShrineSceneController] {}() called", __FUNCTION__);
    this->emit_signal(core::labels::signal::ShrineSceneController::camp_ui_scene_requested);
}

void ShrineSceneController::on_summon_button_pressed() {

}

void ShrineSceneController::on_multi_summon_button_pressed() {

}

void ShrineSceneController::on_save_button_pressed() {

}

void ShrineSceneController::pull(std::int32_t count) {

}

void ShrineSceneController::refresh() {
    const auto& content_catalog = m_runtime->get_content_catalog();
    const auto [current_characters, current_teams] = m_roster_service->get_view();
    //m_displayed_revision = roster.m_revision;
    if (m_roster_count_label) {
        m_roster_count_label->set_text( static_cast<godot::String>(core::GodotStringConverter{std::to_string(current_characters.size())}) );
    }
    const auto& wallet = m_runtime->get_game_state().m_wallet;
    if (m_currency_label) {
        m_currency_label->set_text( static_cast<godot::String>(core::GodotStringConverter{this->resource_cost_text(wallet.get_snapshot(), content_catalog)}) );
    }
    const auto* banner = content_catalog.find(m_banner);
    const bool is_banner_unlocked = banner && std::ranges::all_of(banner->m_required_unlocks,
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
    const auto character_view_result = m_roster_service->get_detailed_character_view(*m_last_character);
    const auto* character_details = std::get_if<CharacterDetailsView>(&character_view_result);
    if (!character_details) {
        m_last_character.reset();
        return;
    }
    if (m_character_name_label) {
        m_character_name_label->set_text(static_cast<godot::String>(core::GodotStringConverter{character_details->m_summary.m_display_name + " #" + std::to_string(character_details->m_summary.m_id.m_value)}));
    }
    if (auto* value = label("%CharacterClassLabel")) {
        const auto* definition = content.find(character_details->m_summary.m_class_id);
        value->set_text(text(definition ? definition->m_name : character_details->m_summary.m_class_id.m_value));
    }
    const std::pair<const char*, Stat_type> labels[]{
        {"%VitalityValue", Stat_type::vitality}, {"%StrengthValue", Stat_type::strength},
        {"%DefenseValue", Stat_type::defense}, {"%AgilityValue", Stat_type::agility},
        {"%IntelligenceValue", Stat_type::intelligence}, {"%SpeedValue", Stat_type::speed}
    };
    for (const auto& [name, stat] : labels) {
        if (auto* value = label(name)) {
            value->set_text(text(std::to_string(character_details->m_stats.get(stat))));
        }
    }
    std::string traits;
    for (const auto& id : character_details->m_traits) {
        if (!traits.empty()) {
            traits += ", ";
        }
        const auto* definition = content.find(id);
        traits += definition ? definition->m_name : id.m_value;
    }
    if (auto* value = label("%TraitNameLabel")) {
        value->set_text(text(traits.empty() ? "None" : traits));
    }
    if (auto* value = label("%PreviewPlaceholder")) {
        value->set_text(text(character_details->m_summary.m_display_name));
    }
}

std::string ShrineSceneController::resource_cost_text(const ResourceBundle& resources, const ContentCatalog& content_catalog) {
    std::string buffer;
    for ( const auto& [resource_id, count] : resources.m_amounts ) {
        if (!buffer.empty()) {
            buffer += ", ";
        }
        const auto* resource_definition = content_catalog.find(resource_id);
        buffer += std::to_string(count) + " " + (resource_definition ? resource_definition->m_name : resource_id.m_value);
    }
    return buffer.empty() ? "0" : buffer;
}