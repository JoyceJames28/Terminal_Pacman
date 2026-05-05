#pragma once

/**
 * @file console.h
 * @brief Tiny Win32 console helpers for terminal rendering.
 *
 * The original project used Win32 console cursor positioning to redraw the maze without
 * reprinting the entire screen every frame.
 */

#ifdef _WIN32
#include <windows.h>
#endif

namespace terminal_pacman {

void clear_screen();
void go_to_xy(short x, short y);

} // namespace terminal_pacman

