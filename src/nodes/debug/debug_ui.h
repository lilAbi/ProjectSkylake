#ifndef PROJECTSKYLAKE_DEBUG_UI_H
#define PROJECTSKYLAKE_DEBUG_UI_H

#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/string.hpp>

#include <string_view>

namespace debug_ui {
    inline godot::String text(std::string_view value) {
        return godot::String::utf8(value.data(), static_cast<std::int64_t>(value.size()));
    }

    inline void status(godot::Label& label, const godot::String& message, const bool error = false) {
        label.add_theme_color_override("font_color", error ? godot::Color(1.0f, 0.62f, 0.58f) : godot::Color(0.55f, 0.86f, 0.76f));
        label.set_text(message);
    }
}

#endif //PROJECTSKYLAKE_DEBUG_UI_H
