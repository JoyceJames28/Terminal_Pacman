#include "pathfinding.h"

#include "game_map.h"

#include <cstring>
#include <vector>

namespace terminal_pacman {

struct Walk {
  short walk_count = 0;
  short x = 0;
  short y = 0;
  short back = -1;
};

static std::vector<Walk> bfs_array;
std::vector<Target> walk_queue;

static void add_array(int x, int y, int wc, int back) {
  if (tmp_map[y][x] == ' ' || tmp_map[y][x] == '.') {
    tmp_map[y][x] = '#';
    Walk tmp;
    tmp.x = static_cast<short>(x);
    tmp.y = static_cast<short>(y);
    tmp.walk_count = static_cast<short>(wc);
    tmp.back = static_cast<short>(back);
    bfs_array.push_back(tmp);
  }
}

void find_path(int enemy_x, int enemy_y, int player_x, int player_y) {
  std::memcpy(tmp_map, map, sizeof(map));
  bfs_array.clear();

  Walk start;
  start.x = static_cast<short>(enemy_x);
  start.y = static_cast<short>(enemy_y);
  start.walk_count = 0;
  start.back = -1;
  bfs_array.push_back(start);

  int i = 0;
  while (i < static_cast<int>(bfs_array.size())) {
    if (bfs_array[i].x == player_x && bfs_array[i].y == player_y) {
      walk_queue.clear();
      Target t;
      while (bfs_array[i].walk_count != 0) {
        t.x = bfs_array[i].x;
        t.y = bfs_array[i].y;
        walk_queue.push_back(t);
        i = bfs_array[i].back;
      }
      break;
    }

    add_array(bfs_array[i].x + 1, bfs_array[i].y, bfs_array[i].walk_count + 1, i);
    add_array(bfs_array[i].x - 1, bfs_array[i].y, bfs_array[i].walk_count + 1, i);
    add_array(bfs_array[i].x, bfs_array[i].y + 1, bfs_array[i].walk_count + 1, i);
    add_array(bfs_array[i].x, bfs_array[i].y - 1, bfs_array[i].walk_count + 1, i);

    i++;
  }

  bfs_array.clear();
}

} // namespace terminal_pacman

