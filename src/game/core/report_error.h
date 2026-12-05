#pragma once

#include "results.h"

#include <source_location>

// Reports a newly detected failure once; return the Error for caller control flow and UI.
[[nodiscard]] Error report_error(Error_code code, std::string message,
                                 std::source_location location = std::source_location::current());
