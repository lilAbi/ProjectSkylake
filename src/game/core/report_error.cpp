#include "report_error.h"
#include "util/console.hpp"

#include <string_view>
#include <utility>

Error report_error(Error_code code, std::string message, std::source_location location) {
    // User-rejected actions are not internal failures, but still deserve a diagnostic.
    const auto level = [code] {
        switch (code) {
            case Error_code::not_found:
            case Error_code::busy:
            case Error_code::insufficient_resources:
            case Error_code::capacity_exceeded:
            case Error_code::locked:
            case Error_code::cancelled:
            case Error_code::already_completed:
                return spdlog::level::warn;
            default:
                return spdlog::level::err;
        }
    }();
    // Keep the result usable even if the diagnostic sink itself fails.
    try {
        const std::string_view file = location.file_name();
        const auto separator = file.find_last_of("/\\");
        Logger::get()->log(
            level,
            "[{}:{}] {}: {}",
            file.substr(separator == std::string_view::npos ? 0 : separator + 1),
            location.line(),
            location.function_name(),
            message
        );
    } catch (...) {
        Logger::get()->critical("{}() failed to report error", __FUNCTION__);
    }
    return Error{.m_code = code, .m_message = std::move(message)};
}
