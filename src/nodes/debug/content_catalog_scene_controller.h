#pragma once

#include "game/content/catalog.h"
#include "game/debug/catalog_inspection.h"
#include "util/console.hpp"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/item_list.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/rich_text_label.hpp>
#include <godot_cpp/classes/tab_container.hpp>
#include <godot_cpp/classes/text_edit.hpp>
#include <godot_cpp/classes/tree.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/core/class_db.hpp>

// Displays a debug snapshot of loaded content with links between related definitions.
class ContentCatalogSceneController : public godot::Control {
    GDCLASS(ContentCatalogSceneController, godot::Control)
    // Remembers a catalog entry and its active detail tab for navigation.
    struct Selection {
        debug::CatalogKey m_key;
        int               m_tab = 0;
    };

public:
    // Uses default initialization for the content catalog scene controller.
    ContentCatalogSceneController() = default;
    // Uses default destruction for the content catalog scene controller.
    ~ContentCatalogSceneController() override = default;

protected:
    // Provides the Godot binding hook for the catalog browser.
    static void _bind_methods();

private:
    // Resolves the controls used to browse and display the catalog.
    inline void get_godot_objects();
    // Connects category, entry, reference, and navigation controls to their callbacks.
    inline void bind_signals();

public:
    // Initializes the browser controls and renders the current projection.
    void _ready() override;
    // Toggles the browser on the debug catalog action and closes it on cancel.
    void _input(const godot::Ref<godot::InputEvent>& event) override;
    // C++-only injection. The scene owns its projection, not GameRuntime.
    // Builds an owned inspection snapshot from the supplied catalog.
    void configure(const ContentCatalog& catalog);
    // Updates the browser to display a catalog load error.
    void configure_error(const std::string& message);

private:
    // Refreshes the browser controls and entries from the current snapshot.
    void rebuild();
    // Switches the visible list to the chosen catalog category.
    void select_category(debug::Catalog_kind kind);
    // Shows an entry on the requested tab and optionally records the previous selection.
    void select_entry(const debug::CatalogKey& key, int tab = 0, bool remember = true);
    // Fills the entry list with definitions from the selected category.
    void populate_entries(debug::Catalog_kind kind);
    // Refreshes the detail panels for the selected definition.
    void render_entry(const debug::CatalogEntry& entry);
    // Renders the selected definition's fields in the details panel.
    void render_fields(const debug::CatalogEntry& entry);
    // Renders the references associated with the selected definition.
    void render_references(const debug::CatalogEntry& entry);
    // Recursively formats a JSON value in the detail panel.
    void append_value(godot::RichTextLabel& label, const debug::CatalogEntry& entry, const nlohmann::ordered_json& value, const std::string& path);
    // Formats a scalar value and links it when it represents a definition reference.
    void append_scalar(godot::RichTextLabel& label, const debug::CatalogEntry& entry, const nlohmann::ordered_json& value, const std::string& path);
    // Writes a clickable catalog entry link.
    void append_link(godot::RichTextLabel& label, const debug::CatalogKey& key);
    // Writes a formatted section heading in the detail panel.
    void append_heading(godot::RichTextLabel& label, const godot::String& value);
    // Updates the browser for the category selected in the tree.
    void on_category_selected();
    // Displays the definition selected in the entry list.
    void on_entry_selected(int64_t index);
    // Follows the catalog reference encoded in the clicked link's metadata.
    void on_reference_clicked(const godot::Variant& metadata);
    // Restores the previous selection from navigation history.
    void on_back_pressed();
    // Hides the catalog browser.
    void on_close_pressed();

private:
    Logger*                          m_logger = Logger::get();
    debug::CatalogSnapshot           m_snapshot;
    std::string                      m_error;
    std::optional<debug::CatalogKey> m_selection;
    std::vector<Selection>           m_history;
    std::vector<std::size_t>         m_entry_indices;
    std::vector<godot::TreeItem*>    m_category_items;
    bool                             m_configured = false;
    bool                             m_ready = false;
    bool                             m_rebuilding = false;

    godot::Tree*          m_categories = nullptr;
    godot::ItemList*      m_entries = nullptr;
    godot::Label*         m_summary = nullptr;
    godot::Label*         m_category_title = nullptr;
    godot::Label*         m_entry_count = nullptr;
    godot::Label*         m_cpp_type = nullptr;
    godot::Label*         m_detail_type = nullptr;
    godot::Label*         m_detail_name = nullptr;
    godot::Label*         m_detail_id = nullptr;
    godot::Label*         m_footer = nullptr;
    godot::Button*        m_back = nullptr;
    godot::Button*        m_close = nullptr;
    godot::TabContainer*  m_tabs = nullptr;
    godot::RichTextLabel* m_fields = nullptr;
    godot::RichTextLabel* m_references = nullptr;
    godot::TextEdit*      m_data = nullptr;
};