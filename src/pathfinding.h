#pragma once

/**
 * @file pathfinding.h
 * @brief BFS pathfinding used by the enemy to chase the player.
 *
 * The enemy uses a simple BFS to compute a shortest path from its current position to the
 * player's position. The resulting path is stored as a stack-like queue of coordinates.
 */

#include <vector>

namespace terminal_pacman {

struct Target {
  short x = 0;
  short y = 0;
};

extern std::vector<Target> walk_queue;

void find_path(int enemy_x, int enemy_y, int player_x, int player_y);

} // namespace terminal_pacman

