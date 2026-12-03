#include "stats.h"

#include <stdexcept>

std::int64_t StatBlock::get(Stat_type stat) const {
    const auto index = static_cast<std::size_t>(stat);
    if (index >= m_values.size()) {
        throw std::out_of_range("Invalid Stat_type");
    }
    return m_values[index];
}