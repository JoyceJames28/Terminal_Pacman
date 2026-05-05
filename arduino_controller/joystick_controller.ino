/**
 * Terminal Pacman Joystick Controller (Arduino)
 *
 * Reads a 2-axis analog joystick and prints single-character direction tokens
 * over serial at 9600 baud:
 *
 *   L, R, U, D
 *
 * The C++ game reads raw bytes from the serial port and scans for these tokens.
 */

const int VRX_PIN = A0; // joystick X axis
const int VRY_PIN = A1; // joystick Y axis

// Thresholds depend on your joystick and wiring. Tune if needed.
const int LOW_THRESHOLD = 100;
const int HIGH_THRESHOLD = 900;

void setup() {
  Serial.begin(9600);
}

void loop() {
  const int xValue = analogRead(VRX_PIN);
  const int yValue = analogRead(VRY_PIN);

  // Horizontal (left/right) from Y axis in the original wiring.
  if (yValue > HIGH_THRESHOLD) {
    Serial.println("L");
  } else if (yValue < LOW_THRESHOLD) {
    Serial.println("R");
  } else {
    Serial.println(" ");
  }

  // Vertical (up/down) from X axis in the original wiring.
  if (xValue < LOW_THRESHOLD) {
    Serial.println("U");
  } else if (xValue > HIGH_THRESHOLD) {
    Serial.println("D");
  } else {
    Serial.println(" ");
  }

  delay(10);
}

