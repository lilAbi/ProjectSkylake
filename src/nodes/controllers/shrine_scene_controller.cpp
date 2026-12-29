#include "shrine_scene_controller.h"

#include "game/app/game_runtime.h"
#include "godot_cpp/classes/label.hpp"
#include "util/constants.hpp"
#include "util/conversions.hpp"
#include "util/engine.hpp"
#include "util/godot_bindings.hpp"

void ShrineSceneController::_bind_methods() {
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
    m_character_portrait = core::gdcast<godot::TextureRect>(get_node_or_null(core::labels::node::Shrine::CharacterPortrait));
    m_portrait_crest = core::gdcast<godot::TextureRect>(get_node_or_null(core::labels::node::Shrine::PortraitCrest));
    m_reveal_animation_player = core::gdcast<godot::AnimationPlayer>(get_node_or_null(core::labels::node::Shrine::SummonReveal));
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
    m_cost_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::CostLabel));
    m_multi_cost_label = core::gdcast<godot::Label>(get_node_or_null(core::labels::node::Shrine::MultiCostLabel));
    m_status_message_label = core::gdcast<godot::Label>(this->get_node_or_null(core::labels::node::Shrine::StatusMessageLabel));
}

void ShrineSceneController::bind_signals() {
    core::connect_signal(m_back_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &ShrineSceneController::on_back_button_pressed));
    core::connect_signal(m_summon_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &ShrineSceneController::on_summon_button_pressed));
    core::connect_signal(m_multi_summon_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &ShrineSceneController::on_multi_summon_button_pressed));
    core::connect_signal(m_save_button, core::labels::signal::BaseButton::pressed, callable_mp(this, &ShrineSceneController::on_save_button_pressed));
}

void ShrineSceneController::_ready() {
    if (core::Engine::is_editor_active())
        return;
    this->get_godot_objects();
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
    // Events trigger refresh; the revision check recovers from a dropped notification.
    m_roster_subscription = m_runtime->get_event_bus().subscribe<RosterChanged>(
        [this](const RosterChanged&) {
            if (m_runtime && m_runtime->get_revision() != m_displayed_revision)
                refresh();
        }
    );
    this->refresh();
    if (m_summon_button && !m_summon_button->is_disabled())
        m_summon_button->grab_focus();
    else if (m_back_button)
        m_back_button->grab_focus();
}

void ShrineSceneController::_process(double delta) {
    if (!core::Engine::is_editor_active() && m_runtime && m_runtime->has_profile() && m_runtime->get_revision() != m_displayed_revision) {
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
    m_logger->debug("[ShrineSceneController] {}() called", __FUNCTION__);
    this->emit_signal(core::labels::signal::ShrineSceneController::camp_ui_scene_requested);
}

void ShrineSceneController::on_summon_button_pressed() {
    m_logger->debug("[ShrineSceneController] {}() called", __FUNCTION__);
    this->pull(1);
}

void ShrineSceneController::on_multi_summon_button_pressed() {
    m_logger->debug("[ShrineSceneController] {}() called", __FUNCTION__);
    this->pull(10);
}

void ShrineSceneController::on_save_button_pressed() {
    if (!m_runtime || !m_runtime->has_profile())
        return;
    const auto saved = m_runtime->save_profile();
    if (m_status_message_label) {
        m_status_message_label->set_text(std::holds_alternative<Error>(saved) ? "Save failed. Check the terminal and retry." : "Game saved.");
    }
}

void ShrineSceneController::pull(std::int32_t count) {
    if (!m_summoning_service || !m_runtime || !m_runtime->has_profile())
        return;
    auto result = m_summoning_service->summon(
        SummonRequest{
            .m_banner = m_banner,
            .m_count = count
        }
    );
    if (const auto* error = std::get_if<Error>(&result)) {
        if (m_status_message_label) {
            m_status_message_label->set_text(static_cast<godot::String>(core::GodotStringConverter{std::string{error->m_message}}));
        }
        if (m_stage_subtitle_label) {
            m_stage_subtitle_label->set_text("");
            m_stage_subtitle_label->set_tooltip_text("");
        }
        refresh();
        return;
    }
    const auto& committed = std::get<SummonResult>(result);
    if (!committed.m_characters.empty()) {
        m_last_character = committed.m_characters.back();
    }
    // A successful summon is already committed. Retrying a save must never repeat a pull.
    //save_with_feedback();
    refresh();
    if (m_status_message_label) {
        const auto added = committed.m_characters.size();
        const auto text = added == 1 && m_character_name_label ? m_character_name_label->get_text() + " joined your roster." : godot::String::num_int64(added) + " characters joined your roster.";
        m_status_message_label->set_text(text);
    }
    // Refresh may also run for unrelated roster events. Only play on a new result.
    if (m_reveal_animation_player && m_last_character) {
        m_reveal_animation_player->stop();
        m_reveal_animation_player->play("reveal");
    }
}

void ShrineSceneController::refresh() {
    // grab game content container
    const auto& content_catalog = m_runtime->get_content_catalog();
    m_displayed_revision = m_runtime->get_revision();
    // update metadata
    if (m_roster_count_label) {
        m_roster_count_label->set_text(godot::String::num_int64(m_runtime->get_game_state().m_roster.m_characters.size()));
    }
    const auto& wallet = m_runtime->get_game_state().m_wallet;
    if (m_currency_label) {
        m_currency_label->set_text(godot::String::num_int64(wallet.get_balance_for_resource(ResourceID{"resource.summon_token"})));
    }
    //check if banners exist
    const auto banners = m_summoning_service->get_banners();
    auto       banner = std::ranges::find_if(banners, [this](const BannerView& entry) {
        return entry.m_id == m_banner && entry.m_unlocked;
    });
    if (banner == banners.end()) {
        banner = std::ranges::find_if(banners, [](const BannerView& entry) {
            return entry.m_unlocked;
        });
        m_banner = banner == banners.end() ? BannerID{} : banner->m_id;
    }
    const bool available = banner != banners.end();
    if (m_cost_label) {
        m_cost_label->set_text(
            available ? godot::String::utf8(resource_cost_text(banner->m_cost_per_summon, content_catalog).c_str()) : godot::String("No unlocked banner")
        );
    }
    if (m_multi_cost_label) {
        m_multi_cost_label->set_text(
            available && banner->m_cost_for_ten ? godot::String::utf8(resource_cost_text(*banner->m_cost_for_ten, content_catalog).c_str()) : godot::String("Unavailable")
        );
    }
    const bool can_pull = available && banner->m_affordable;
    const bool can_pull_ten = available && banner->m_affordable_ten;
    const bool move_focus = (!can_pull && m_summon_button && m_summon_button->has_focus()) || (!can_pull_ten && m_multi_summon_button && m_multi_summon_button->has_focus());
    if (m_summon_button)
        m_summon_button->set_disabled(!can_pull);
    if (m_multi_summon_button)
        m_multi_summon_button->set_disabled(!can_pull_ten);
    if (m_save_button)
        m_save_button->set_disabled(!m_runtime->has_profile());
    if (move_focus) {
        if (m_summon_button && !m_summon_button->is_disabled())
            m_summon_button->grab_focus();
        else if (m_back_button)
            m_back_button->grab_focus();
    }
    if (!m_last_character)
        return;
    // A roster clear or profile reload can invalidate the most recent reveal.
    if (!m_runtime->get_game_state().m_roster.m_characters.contains(*m_last_character)) {
        clear_preview();
        if (m_status_message_label)
            m_status_message_label->set_text("Roster updated.");
        return;
    }
    const auto  character_view_result = m_roster_service->get_detailed_character_view(*m_last_character);
    const auto* character_details = std::get_if<CharacterDetailsView>(&character_view_result);
    if (!character_details) {
        clear_preview();
        return;
    }
    const auto& summary = character_details->m_summary;
    this->show_class_art(summary.m_class_id);
    if (m_stage_title_label)
        m_stage_title_label->set_text("SUMMONED");
    if (m_character_name_label) {
        const auto name = godot::String::utf8(summary.m_display_name.c_str());
        m_character_name_label->set_text(name);
        m_character_name_label->set_tooltip_text(name);
    }
    if (m_character_class_label) {
        const auto* definition = content_catalog.find(summary.m_class_id);
        const auto& class_name = definition ? definition->m_name : summary.m_class_id.m_value;
        auto        line = "Lv. " + godot::String::num_int64(summary.m_level) + U"    \u00b7    #" + godot::String::num_int64(summary.m_id.m_value);
        if (summary.m_display_name != class_name)
            line = godot::String::utf8(class_name.c_str()) + "    " + line;
        m_character_class_label->set_text(line);
        m_character_class_label->set_tooltip_text(line);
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
            label->set_text(godot::String::num_int64(character_details->m_stats.get(stat)));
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
}

void ShrineSceneController::show_class_art(const ClassID& class_id) {
    // ClassSprite and ClassPortrait are icon groups in the screen's Theme.
    const godot::StringName class_key = godot::String::utf8(class_id.m_value.c_str()).trim_prefix("class.");
    const auto              apply = [this, &class_key](godot::TextureRect* target, const godot::StringName& group) {
        if (!target)
            return false;
        godot::Ref<godot::Texture2D> texture;
        if (!class_key.is_empty() && this->has_theme_icon(class_key, group))
            texture = this->get_theme_icon(class_key, group);
        target->set_texture(texture);
        target->set_visible(texture.is_valid());
        return texture.is_valid();
    };
    const bool has_sprite = apply(m_character_preview, "ClassSprite");
    const bool has_portrait = apply(m_character_portrait, "ClassPortrait");
    if (m_portrait_crest)
        m_portrait_crest->set_visible(!has_portrait);
    if (m_preview_place_holder_label) {
        m_preview_place_holder_label->set_visible(!has_sprite);
        if (!has_sprite)
            m_preview_place_holder_label->set_text("Character artwork unavailable");
    }
}

void ShrineSceneController::clear_preview() {
    // reset "reveal" animation
    m_last_character.reset();
    if (m_reveal_animation_player)
        m_reveal_animation_player->stop();
    // reset summon image
    this->show_class_art(ClassID{});
    if (m_preview_place_holder_label)
        m_preview_place_holder_label->set_text("Summon to reveal a character");
    //clear stage labels
    if (m_stage_title_label)
        m_stage_title_label->set_text("AWAITING SUMMON");
    // clear character labels
    if (m_character_name_label) {
        m_character_name_label->set_text("No character");
        m_character_name_label->set_tooltip_text("");
    }
    if (m_character_class_label)
        m_character_class_label->set_tooltip_text("");
    for (auto* label : {m_character_class_label, m_vitality_label, m_strength_label, m_defense_label, m_agility_label, m_intelligence_label, m_speed_label, m_trait_name_label}) {
        if (label)
            label->set_text(U"\u2014");
    }
}

std::string ShrineSceneController::resource_cost_text(const ResourceBundle& resources, const ContentCatalog& content_catalog) {
    std::string buffer;
    for (const auto& [resource_id, count] : resources.m_amounts) {
        if (!buffer.empty()) {
            buffer += ", ";
        }
        if (resource_id.m_value == "resource.summon_token") {
            buffer += std::to_string(count) + (count == 1 ? " ticket" : " tickets");
            continue;
        }
        const auto* resource_definition = content_catalog.find(resource_id);
        buffer += std::to_string(count) + " " + (resource_definition ? resource_definition->m_name : resource_id.m_value);
    }
    return buffer.empty() ? "0" : buffer;
}