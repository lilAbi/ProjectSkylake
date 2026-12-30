#pragma once

#include "game/debug/catalog_inspection.h"

#include <string>

namespace core::inline labels {

    //defined signals
    namespace signal {

        namespace CampUISceneController {
            constexpr inline auto shrine_scene_requested{"shrine_scene_requested"};
        }

        namespace SaveSceneController {
            constexpr inline auto game_title_requested{"game_title_requested"};
            constexpr inline auto start_game_requested{"start_game_requested"};
        }

        namespace ShrineSceneController {
            constexpr inline auto camp_ui_scene_requested{"camp_ui_scene_requested"};
        }

        namespace TitleSceneController {
            constexpr inline auto new_game_requested{"new_game_requested"};
            constexpr inline auto load_game_requested{"load_game_requested"};
        }

        //GODOT API
        //godot "Button" node signals
        namespace BaseButton {
            constexpr inline auto pressed{"pressed"};
            constexpr inline auto mouse_entered{"mouse_entered"};
            constexpr inline auto mouse_exited{"mouse_exited"};
            constexpr inline auto button_down{"button_down"};
            constexpr inline auto button_up{"button_up"};
        }

        namespace ConfirmationDialog {
            constexpr inline auto confirmed{"confirmed"};
            constexpr inline auto canceled{"canceled"};
        }

        //godot "Control" node signals
        namespace Control {
            constexpr inline auto gui_input{"gui_input"};
            constexpr inline auto mouse_entered{"mouse_entered"};
            constexpr inline auto mouse_exited{"mouse_exited"};
        }

        namespace ItemList {
            constexpr inline auto item_selected{"item_selected"};
        }

        namespace Timer {
            constexpr inline auto timeout{"timeout"};
        }

        namespace Transition {
            constexpr inline auto load_character_creator{"load_character_creator"};
            constexpr inline auto load_game_serialization{"load_game_serialization"};
            constexpr inline auto load_battle_menu{"load_battle_menu"};
            constexpr inline auto load_tactics_battle{"load_tactics_battle"};
            constexpr inline auto load_home{"load_home"};
            constexpr inline auto start_tactics_battle{"start_tactics_battle"};
            constexpr inline auto open_player_roster{"open_player_roster"};
        }

        namespace Tween {
            constexpr inline auto finished{"finished"};
        }

        namespace RichTextLabel {
            constexpr inline auto meta_clicked{"meta_clicked"};
        }

    }

    //labels of nodes in a scene
    namespace node {

        namespace CampUI {
            constexpr inline auto BarracksButton{"%BarracksButton"};
            constexpr inline auto WarTableButton{"%WarTableButton"};
            constexpr inline auto ForgeButton{"%ForgeButton"};
            constexpr inline auto CampfireButton{"%CampfireButton"};
            constexpr inline auto AdventureButton{"%AdventureButton"};
            constexpr inline auto ShrineButton{"%ShrineButton"};
            constexpr inline auto PointsDisplay{"%PointsDisplay"};
            constexpr inline auto SummonCurrencyDisplay{"%SummonCurrencyDisplay"};
            constexpr inline auto FloorProgressDisplay{"%FloorProgressDisplay"};
        }

        namespace ContentCatalogBrowser {
            constexpr inline auto CloseButton{"%CloseButton"};
            constexpr inline auto CatalogSummary{"%CatalogSummary"};
            constexpr inline auto Categories{"%Categories"};
            constexpr inline auto CategoryTitle{"%CategoryTitle"};
            constexpr inline auto EntryCount{"%EntryCount"};
            constexpr inline auto Entries{"%Entries"};
            constexpr inline auto CppType{"%CppType"};
            constexpr inline auto DetailType{"%DetailType"};
            constexpr inline auto BackButton{"%BackButton"};
            constexpr inline auto DetailName{"%DetailName"};
            constexpr inline auto DetailID{"%DetailID"};
            constexpr inline auto InspectorTabs{"%InspectorTabs"};
            constexpr inline auto FieldsText{"%FieldsText"};
            constexpr inline auto ReferencesText{"%ReferencesText"};
            constexpr inline auto DataText{"%DataText"};
            constexpr inline auto SelectionPath{"%SelectionPath"};
        }

        namespace Main {
            constexpr inline auto ScreenRoot{"%ScreenRoot"};
            constexpr inline auto ActivityRoot{"%ActivityRoot"};
            constexpr inline auto SceneCoordinator{"%SceneCoordinator"};
            constexpr inline auto SaveController{"%SaveController"};
            constexpr inline auto AudioController{"%AudioController"};
            constexpr inline auto InputController{"%InputController"};
            constexpr inline auto GameApplication{"%GameApplication"};
            constexpr inline auto DebugRoot{"%DebugRoot"};
            constexpr inline auto ContentCatalog{"ContentCatalog"};
        }

        namespace Title {
            constexpr inline auto NewGameButton{"%NewGameButton"};
            constexpr inline auto LoadButton{"%LoadButton"};
            constexpr inline auto SettingsButton{"%SettingsButton"};
            constexpr inline auto QuitButton{"%QuitButton"};
        }

        namespace Save {
            constexpr inline auto Slot1Button{"%Slot1Button"};
            constexpr inline auto Slot2Button{"%Slot2Button"};
            constexpr inline auto Slot3Button{"%Slot3Button"};
            constexpr inline auto BackButton{"%BackButton"};
            constexpr inline auto StatusLabel{"%StatusLabel"};
            constexpr inline auto TitleLabel{"%TitleLabel"};
            constexpr inline auto Summary{"Summary"};
            constexpr inline auto Details{"Details"};
            constexpr inline auto Landscape{"Landscape"};
            constexpr inline auto Empty{"Empty"};
        }

        namespace Shrine {
            constexpr inline auto BackButton{"%BackButton"};
            constexpr inline auto SaveButton{"%SaveButton"};
            constexpr inline auto SummonButton{"%SummonButton"};
            constexpr inline auto MultiSummonButton{"%MultiSummonButton"};
            constexpr inline auto CurrencyLabel{"%CurrencyLabel"};
            constexpr inline auto RosterCountLabel{"%RosterCountLabel"};
            constexpr inline auto StageTitleLabel{"%StageTitle"};
            constexpr inline auto CharacterPreview{"%CharacterPreview"};
            constexpr inline auto CharacterPortrait{"%CharacterPortrait"};
            constexpr inline auto PortraitCrest{"%PortraitCrest"};
            constexpr inline auto SummonReveal{"%SummonReveal"};
            constexpr inline auto PreviewPlaceholder{"%PreviewPlaceholder"};
            constexpr inline auto StageSubtitleLabel{"%StageSubtitle"};
            constexpr inline auto CharacterNameLabel{"%CharacterNameLabel"};
            constexpr inline auto CharacterClassLabel{"%CharacterClassLabel"};
            constexpr inline auto VitalityValue{"%VitalityValue"};
            constexpr inline auto StrengthValue{"%StrengthValue"};
            constexpr inline auto DefenseValue{"%DefenseValue"};
            constexpr inline auto AgilityValue{"%AgilityValue"};
            constexpr inline auto IntelligenceValue{"%IntelligenceValue"};
            constexpr inline auto SpeedValue{"%SpeedValue"};
            constexpr inline auto TraitNameLabel{"%TraitNameLabel"};
            constexpr inline auto MultiCostLabel{"%MultiCostLabel"};
            constexpr inline auto CostLabel{"%CostLabel"};
            constexpr inline auto StatusMessageLabel{"%StatusMessageLabel"};
        }

        namespace debug {

            namespace SaveDebugToolController {
                constexpr inline auto SaveNow{"%SaveNow"};
                constexpr inline auto ReloadSlot{"%ReloadSlot"};
                constexpr inline auto ReloadConfirmation{"%ReloadConfirmation"};
                constexpr inline auto SaveStatus{"%SaveStatus"};
                constexpr inline auto RefreshSlots{"%RefreshSlots"};
            }

            namespace RosterDebugToolController {
                constexpr inline auto CharacterList{"%CharacterList"};
                constexpr inline auto RosterCount{"%RosterCount"};
                constexpr inline auto CharacterTitle{"%CharacterTitle"};
                constexpr inline auto CharacterDetails{"%CharacterDetails"};
                constexpr inline auto ClearRoster{"%ClearRoster"};
                constexpr inline auto ClearRosterConfirmation{"%ClearRosterConfirmation"};
                constexpr inline auto RosterStatus{"%RosterStatus"};
            }


        }

    } //END OF "NODE" NAMESPACE

    namespace animations {
    }

    //paths to files
    namespace path {
        //.tscn related files
        namespace scene {

            namespace ui {

                namespace camp {
                    constexpr inline auto camp_ui{"res://scenes/ui/camp/camp_ui_v2.tscn"};
                }

                namespace title {
                    constexpr inline auto title{"res://scenes/ui/title/title_v2.tscn"};
                    constexpr inline auto save{"res://scenes/ui/title/save_v3.tscn"};
                }

                namespace summon {
                    constexpr inline auto shrine{"res://scenes/ui/summon/shrine.tscn"};
                }

            }

            namespace debug {
                constexpr inline auto content_catalog{"res://scenes/debug/content_catalog.tscn"};
            }

        }

        //.tres related files
        namespace resource {

        }

        //asset related files
        namespace asset { //possibly can remove

        }

        namespace folder { //possibly can remove

        }

    }

    enum class LayerID : uint32_t {
        Player = 0x00000001,
        NPCs = 0x00000002,
        Projectiles = 0x00000004,
        Walls = 0x00000008,
        DamageZones = 0x00000010,
        DeathZones = 0x00000020,
        PhysicsObjects = 0x00000040,
        Layer08 = 0x00000080,
        Layer09 = 0x00000100,
        Layer10 = 0x00000200,
        Layer11 = 0x00000400,
        Layer12 = 0x00000800,
        Layer13 = 0x00001000,
        Layer14 = 0x00002000,
        Layer15 = 0x00004000,
        Layer16 = 0x00008000,
    };

}