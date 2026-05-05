#include "console.h"
#include "game_map.h"
#include "joystick_serial.h"
#include "pathfinding.h"
#include "scoreboard.h"
#include "serial_port.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using terminal_pacman::HorizontalDir;
using terminal_pacman::JoystickState;
using terminal_pacman::Scoreboard;
using terminal_pacman::SerialPort;
using terminal_pacman::VerticalDir;

/**
 * Terminal Pacman / Maze Runner main loop.
 *
 * The game state is updated in a fixed-timestep loop:
 * - Read the latest serial bytes from the Arduino (if connected)
 * - Parse for direction tokens (L/R/U/D)
 * - Apply movement if the destination tile is walkable
 * - Recompute the enemy path using BFS when the player moves
 * - Render deltas by moving the console cursor
 */
int main() {
  // Win32 serial device path (example). Change to your Arduino's COM port.
  // On Raspberry Pi/Linux this would look like "/dev/ttyACM0" with a different serial implementation.
  const char port[] = "\\\\.\\COM8";

  SerialPort arduino(port);
  if (arduino.is_connected()) {
    std::cout << "Serial connection established on " << port << "\n\n";
  } else {
    std::cout << "Warning: serial connection not available. The game will still run, but no joystick input will be read.\n\n";
  }

  bool running = true;
  int x = 15; // player start x
  int y = 16; // player start y
  int old_x = x;
  int old_y = y;
  int pts = 0;

  int ex = 1; // enemy start x
  int ey = 1; // enemy start y

  Scoreboard scoreboard;

  std::cout << "\n************* TERMINAL PACMAN (MAZE RUNNER) *************\n\n";
  std::cout << "Controls: Arduino joystick over serial (9600 baud).\n";
  std::cout << "Goal: eat dots to gain points, avoid the enemy.\n\n";

  scoreboard.display_top_5();

  std::string player_name;
  std::cout << "Enter player name: ";
  std::getline(std::cin, player_name);
  std::transform(player_name.begin(), player_name.end(), player_name.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

  scoreboard.ensure_player_exists(player_name);

  int speedmod = 3;
  int hearts_left = 3;

  terminal_pacman::clear_screen();
  terminal_pacman::show_map();

  terminal_pacman::go_to_xy(32, 16);
  std::cout << "Hearts left: <3 <3 <3 ";

  terminal_pacman::go_to_xy(static_cast<short>(x), static_cast<short>(y));
  std::cout << "<";

  int frame = 0;
  terminal_pacman::find_path(ex, ey, x, y);

  char player_char = '<';

  char serial_buf[terminal_pacman::kMaxSerialDataLength] = {};

  while (running) {
    // ---- Serial joystick read (Arduino -> C++ game) ----
    //
    // The Arduino sends ASCII direction tokens (`L/R/U/D`) via Serial.println().
    // A single read can return:
    // - a partial token
    // - a token plus CR/LF
    // - multiple tokens at once
    //
    // So we treat each read as a raw chunk and scan for the presence of tokens.
    JoystickState js;
    if (arduino.is_connected()) {
      const int n = arduino.read(serial_buf, terminal_pacman::kMaxSerialDataLength);
      if (n > 0) {
        js = terminal_pacman::parse_joystick_tokens(std::string_view(serial_buf, static_cast<size_t>(n)));
      }
    }

    terminal_pacman::go_to_xy(static_cast<short>(x), static_cast<short>(y));
    std::cout << ' ';

    old_x = x;
    old_y = y;

    // Player movement based on latest joystick state.
    if (js.vertical == VerticalDir::Up) {
      if (terminal_pacman::map[y - 1][x] == '.') {
        y--;
        pts++;
      } else if (terminal_pacman::map[y - 1][x] == ' ') {
        y--;
      }
      player_char = 'v';
    } else if (js.vertical == VerticalDir::Down) {
      if (terminal_pacman::map[y + 1][x] == '.') {
        y++;
        pts++;
      } else if (terminal_pacman::map[y + 1][x] == ' ') {
        y++;
      }
      player_char = '^';
    }

    if (js.horizontal == HorizontalDir::Left) {
      if (terminal_pacman::map[y][x - 1] == '.') {
        x--;
        pts++;
      } else if (terminal_pacman::map[y][x - 1] == ' ') {
        x--;
      }
      player_char = '>';
    } else if (js.horizontal == HorizontalDir::Right) {
      if (terminal_pacman::map[y][x + 1] == '.') {
        x++;
        pts++;
      } else if (terminal_pacman::map[y][x + 1] == ' ') {
        x++;
      }
      player_char = '<';
    }

    if (old_x != x || old_y != y) {
      terminal_pacman::find_path(ex, ey, x, y);
    }

    terminal_pacman::go_to_xy(static_cast<short>(x), static_cast<short>(y));
    std::cout << player_char;

    terminal_pacman::map[ey][ex] = '.';
    terminal_pacman::go_to_xy(static_cast<short>(ex), static_cast<short>(ey));
    std::cout << ".";

    if (frame % speedmod == 0 && !terminal_pacman::walk_queue.empty()) {
      ex = terminal_pacman::walk_queue.back().x;
      ey = terminal_pacman::walk_queue.back().y;
      terminal_pacman::walk_queue.pop_back();
    }

    terminal_pacman::go_to_xy(static_cast<short>(ex), static_cast<short>(ey));
    std::cout << "E";

    if (ex == x && ey == y) {
      hearts_left--;
      terminal_pacman::go_to_xy(32, 1);
      if (hearts_left > 0) {
        std::cout << "YOU LOST ONE LIFE                 ";
        x = 15;
        y = 16;
        terminal_pacman::go_to_xy(static_cast<short>(x), static_cast<short>(y));
        std::cout << "<";
      } else {
        running = false;
        std::cout << "YOU LOSE :(                       ";
      }

      terminal_pacman::go_to_xy(32, 16);
      std::cout << "Hearts left: ";
      for (int j = 0; j < hearts_left; j++) {
        std::cout << "<3 ";
      }
      std::cout << "           ";

#ifdef _WIN32
      Sleep(3000);
#endif
    }

    terminal_pacman::go_to_xy(32, 1);
    std::cout << "Your current points are: " << pts << "   ";

#ifdef _WIN32
    Sleep(100);
#endif
    frame++;
  }

  terminal_pacman::clear_screen();
  std::cout << "Game over! Your score was " << pts << ".\n";
  scoreboard.update_player_score(player_name, pts);
  return 0;
}

