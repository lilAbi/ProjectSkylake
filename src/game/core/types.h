#ifndef PROJECTSKYLAKE_TYPES_H
#define PROJECTSKYLAKE_TYPES_H
#include <compare>
#include <cstdint>
#include <string>

// Identifies a version of game state for callers that need to detect stale changes.
struct Revision {
    std::int64_t m_value{};
    // Compares instances using the declared field order.
    auto         operator<=>(const Revision&) const = default;
};

// Identifies a generation of an activity independently of the game-state revision.
struct ActivityGeneration {
    std::int64_t m_value{};
    // Compares instances using the declared field order.
    auto         operator<=>(const ActivityGeneration&) const = default;
};

// Wraps the game's one-based floor number.
struct FloorNumber {
    std::int64_t m_value{1};
    // Compares instances using the declared field order.
    auto         operator<=>(const FloorNumber&) const = default;
};

// Identifies a numbered save slot.
struct SaveSlot {
    std::int32_t m_value{};
    // Compares instances using the declared field order.
    auto         operator<=>(const SaveSlot&) const = default;
};

// Wraps a seed used for reproducible random generation.
struct Seed {
    std::uint64_t m_value{};
    // Compares instances using the declared field order.
    auto          operator<=>(const Seed&) const = default;
};

// Represents a value in ten-thousandths, with 10,000 representing 100%.
struct BasisPoints {
    std::int32_t m_value{};
};

// 10,000 == 100%.
// Identifies a battlefield tile by its horizontal and vertical coordinates.
struct GridPosition {
    std::int32_t m_x{};
    std::int32_t m_y{};
    // Compares instances using the declared field order.
    auto         operator<=>(const GridPosition&) const = default;
};

// Records the seed and version information associated with generated data.
struct GenerationMetadata {
    Seed          m_seed;
    std::uint32_t m_generator_version{1};
    std::string   m_content_version;
};

#endif //PROJECTSKYLAKE_TYPES_H
