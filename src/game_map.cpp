#include "game_map.h"

#include <iostream>

namespace terminal_pacman {

char tmp_map[kMapRows][kMapCols];

char map[kMapRows][kMapCols] = {
    "+-----------------------------+",
    "|                             |",
    "|                             |",
    "|## ########### ##   #########|",
    "|   |                         |",
    "| | |### |  |           |     |",
    "| |      |  | |###  |   |  |  |",
    "| | #####|  | |      ## |     |",
    "| |           |###  |      |  |",
    "| |##### ###         ##       |",
    "|          ######  ####### ###|",
    "|                             |",
    "|# ### ####      ###   #######|",
    "|                             |",
    "|                             |",
    "|                             |",
    "|                             |",
    "+-----------------------------+",
};

void show_map() {
  for (int i = 0; i < kMapRows; i++) {
    std::cout << map[i] << std::endl;
  }
}

} // namespace terminal_pacman

