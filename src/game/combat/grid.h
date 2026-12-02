#ifndef PROJECTSKYLAKE_GRID_H
#define PROJECTSKYLAKE_GRID_H

#include "game/core/types.h"

#include <vector>

// Stores a tile's walkability, movement cost, elevation, and sight blocking.
struct GridTile {
    bool         m_walkable{true};
    std::int32_t m_movement_cost{1};
    std::int32_t m_elevation{};
    bool         m_blocks_sight{};
};

// Represents a rectangular battlefield and provides tile and neighbor queries.
class Grid {
public:
    // Constructs a grid from its dimensions and tile data.
    Grid(std::int32_t width, std::int32_t height, std::vector<GridTile>);
    // Checks whether a position lies within the grid bounds.
    bool                      contains(GridPosition) const;
    // Looks up the tile at the requested position.
    const GridTile*           tile(GridPosition) const;
    // Returns neighboring positions within the grid.
    std::vector<GridPosition> neighbors(GridPosition) const;
    // Returns the number of columns.
    std::int32_t              width() const;
    // Returns the number of rows.
    std::int32_t              height() const;

private:
    std::int32_t          m_width{};
    std::int32_t          m_height{};
    std::vector<GridTile> m_tiles;
};

#endif //PROJECTSKYLAKE_GRID_H
