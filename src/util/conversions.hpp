#pragma once

#include <concepts>
#include <string>
#include <string_view>
#include <type_traits>

#include <godot_cpp/core/object.hpp>
#include <godot_cpp/variant/char_string.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/string_name.hpp>

#include "assert.hpp"

namespace core::inline utils {
    // Converts UTF-8 bytes without requiring a null-terminated string_view.
    struct GodotStringConverter {
        explicit GodotStringConverter(std::string_view str) : m_str(str) {}
        explicit operator godot::String() const {
            return godot::String::utf8(m_str.data(), static_cast<int64_t>(m_str.size()));
        }
        std::string m_str;
    };

    template <typename TOut, typename TIn>
        requires std::derived_from<std::remove_cvref_t<TIn>, godot::Object>
    constexpr inline TOut* gdcast(TIn* obj) {
        return godot::Object::cast_to<TOut>(obj);
    }

    template <typename TOut>
    inline auto to(const auto& in) -> TOut {
        return TOut(in);
    }

    template <>
    inline auto to(const godot::String& in) -> std::string {
        static_assert(std::is_same_v<godot::String, std::remove_cvref_t<decltype(in)>>);
        return std::string(in.utf8().ptr());
    }

    template <>
    inline auto to(const godot::StringName& in) -> std::string {
        static_assert(std::is_same_v<godot::StringName, std::remove_cvref_t<decltype(in)>>);
        godot::String tmp(in);
        return std::string(tmp.utf8().ptr());
    }
}
