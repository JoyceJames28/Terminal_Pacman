#pragma once

/**
 * @file serial_port.h
 * @brief Minimal serial port wrapper used to read joystick commands from an Arduino.
 *
 * This project originally used an Arduino + analog joystick to send ASCII direction tokens
 * over USB serial at 9600 baud. The C++ game reads those bytes each frame and translates
 * them into movement inside the main game loop.
 *
 * NOTE: This implementation is Win32/COM-port based (uses `CreateFileA`, `ReadFile`, etc.).
 * On Raspberry Pi/Linux, you'd typically replace this with a POSIX serial implementation
 * (e.g., termios + `/dev/ttyACM0`).
 */

#include <cstdint>

#ifdef _WIN32
#include <windows.h>
#endif

namespace terminal_pacman {

constexpr unsigned int kMaxSerialDataLength = 255;
constexpr unsigned int kArduinoWaitTimeMs = 2000;

class SerialPort {
public:
  /**
   * @param port_name Win32 device path (e.g. `"\\\\.\\COM8"`).
   */
  explicit SerialPort(const char* port_name);
  ~SerialPort();

  SerialPort(const SerialPort&) = delete;
  SerialPort& operator=(const SerialPort&) = delete;

  /**
   * @brief Read up to `buf_size` bytes into `buffer`.
   * @return number of bytes read; 0 if no data available.
   */
  int read(char* buffer, unsigned int buf_size);

  /**
   * @brief Write `buf_size` bytes from `buffer` to the port.
   */
  bool write(const char* buffer, unsigned int buf_size);

  /**
   * @brief True if the port was opened and configured successfully.
   */
  bool is_connected() const;

private:
#ifdef _WIN32
  HANDLE handler_ = INVALID_HANDLE_VALUE;
  COMSTAT status_ = {};
  DWORD errors_ = 0;
#endif
  bool connected_ = false;
};

} // namespace terminal_pacman

