#include "console.h"

#include <cstdlib>

namespace terminal_pacman {

void clear_screen() {
#ifdef _WIN32
  std::system("cls");
#else
  std::system("clear");
#endif
}

void go_to_xy(short x, short y) {
#ifdef _WIN32
  HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
  COORD position = {x, y};
  SetConsoleCursorPosition(hStdout, position);
#else
  (void)x;
  (void)y;
#endif
}

} // namespace terminal_pacman

