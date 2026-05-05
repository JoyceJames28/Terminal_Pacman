#pragma once

/**
 * @file game_map.h
 * @brief The maze layout and rendering helper.
 *
 * The maze is represented as a fixed-size 2D char grid. The enemy pathfinding uses a
 * temporary copy (`tmp_map`) to mark visited nodes during BFS.
 */

namespace terminal_pacman {

constexpr int kMapRows = 18;
constexpr int kMapCols = 32;

extern char tmp_map[kMapRows][kMapCols];
extern char map[kMapRows][kMapCols];

void show_map();

} // namespace terminal_pacman

