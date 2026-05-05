#include "serial_port.h"

#include <cstdio>

namespace terminal_pacman {

SerialPort::SerialPort(const char* port_name) {
#ifdef _WIN32
  handler_ = CreateFileA(
      static_cast<LPCSTR>(port_name),
      GENERIC_READ | GENERIC_WRITE,
      0,
      NULL,
      OPEN_EXISTING,
      FILE_ATTRIBUTE_NORMAL,
      NULL);

  if (handler_ == INVALID_HANDLE_VALUE) {
    if (GetLastError() == ERROR_FILE_NOT_FOUND) {
      std::printf("ERROR: serial port not found: %s\n", port_name);
    } else {
      std::printf("ERROR: failed to open serial port\n");
    }
    connected_ = false;
    return;
  }

  DCB dcb = {0};
  if (!GetCommState(handler_, &dcb)) {
    std::printf("ERROR: failed to get serial parameters\n");
    connected_ = false;
    return;
  }

  dcb.BaudRate = CBR_9600;
  dcb.ByteSize = 8;
  dcb.StopBits = ONESTOPBIT;
  dcb.Parity = NOPARITY;
  dcb.fDtrControl = DTR_CONTROL_ENABLE;

  if (!SetCommState(handler_, &dcb)) {
    std::printf("ERROR: failed to set serial parameters\n");
    connected_ = false;
    return;
  }

  connected_ = true;
  PurgeComm(handler_, PURGE_RXCLEAR | PURGE_TXCLEAR);
  Sleep(kArduinoWaitTimeMs);
#else
  (void)port_name;
  connected_ = false;
#endif
}

SerialPort::~SerialPort() {
#ifdef _WIN32
  if (connected_) {
    connected_ = false;
    CloseHandle(handler_);
  }
#endif
}

int SerialPort::read(char* buffer, unsigned int buf_size) {
#ifdef _WIN32
  if (!connected_ || handler_ == INVALID_HANDLE_VALUE) {
    return 0;
  }

  DWORD bytes_read = 0;
  unsigned int to_read = 0;

  ClearCommError(handler_, &errors_, &status_);
  if (status_.cbInQue > 0) {
    to_read = status_.cbInQue > buf_size ? buf_size : status_.cbInQue;
  }

  if (to_read == 0) {
    return 0;
  }

  if (ReadFile(handler_, buffer, to_read, &bytes_read, NULL)) {
    return static_cast<int>(bytes_read);
  }

  return 0;
#else
  (void)buffer;
  (void)buf_size;
  return 0;
#endif
}

bool SerialPort::write(const char* buffer, unsigned int buf_size) {
#ifdef _WIN32
  if (!connected_ || handler_ == INVALID_HANDLE_VALUE) {
    return false;
  }

  DWORD bytes_sent = 0;
  if (!WriteFile(handler_, (void*)buffer, buf_size, &bytes_sent, 0)) {
    ClearCommError(handler_, &errors_, &status_);
    return false;
  }

  return true;
#else
  (void)buffer;
  (void)buf_size;
  return false;
#endif
}

bool SerialPort::is_connected() const {
  return connected_;
}

} // namespace terminal_pacman

