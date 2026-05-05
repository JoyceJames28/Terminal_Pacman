#include "joystick_serial.h"

#include <string_view>

namespace terminal_pacman {

JoystickState parse_joystick_tokens(std::string_view raw) {
  JoystickState state;

  // Horizontal axis
  if (raw.find('R') != std::string_view::npos) {
    state.horizontal = HorizontalDir::Right;
  } else if (raw.find('L') != std::string_view::npos) {
    state.horizontal = HorizontalDir::Left;
  } else {
    state.horizontal = HorizontalDir::None;
  }

  // Vertical axis
  if (raw.find('U') != std::string_view::npos) {
    state.vertical = VerticalDir::Up;
  } else if (raw.find('D') != std::string_view::npos) {
    state.vertical = VerticalDir::Down;
  } else {
    state.vertical = VerticalDir::None;
  }

  return state;
}

} // namespace terminal_pacman

