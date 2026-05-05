#pragma once

/**
 * @file joystick_serial.h
 * @brief Parse Arduino joystick direction tokens read over serial.
 *
 * ## Wire protocol (Arduino -> C++ game)
 *
 * The Arduino reads an analog joystick (VRX/VRY) and prints *direction tokens* over serial:
 *
 * - `"L"` when the stick is pushed left
 * - `"R"` when pushed right
 * - `"U"` when pushed up
 * - `"D"` when pushed down
 *
 * The original sketch used `Serial.println("L")` etc, meaning the C++ side may receive
 * tokens mixed with `\r\n` line endings (and sometimes multiple tokens in one read call).
 *
 * The C++ game therefore:
 * - reads a raw byte buffer each frame
 * - searches the buffer for the presence of `L/R/U/D`
 * - exposes a simple `JoystickState` the main loop can consume
 */

#include <string_view>

namespace terminal_pacman {

enum class HorizontalDir : char { None = ' ', Left = 'L', Right = 'R' };
enum class VerticalDir : char { None = ' ', Up = 'U', Down = 'D' };

struct JoystickState {
  HorizontalDir horizontal = HorizontalDir::None;
  VerticalDir vertical = VerticalDir::None;
};

/**
 * @brief Parse a raw serial chunk into a joystick state.
 *
 * If multiple tokens appear in one chunk, the parser chooses the first matching token
 * found for each axis (order does not matter for this game loop).
 */
JoystickState parse_joystick_tokens(std::string_view raw);

} // namespace terminal_pacman

