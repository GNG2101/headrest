#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <Arduino.h>

// Pin definitions
const int BUTTON_PIN = 2;     // main hold button
const int TOUCH_PIN = 3;      // touch sensor input
const int SW_PIN = 8;         // joystick push button (optional)
const int LED_PIN = 13;       // built-in LED
const int X_PIN = A0;         // joystick X-axis
const int Y_PIN = A1;         // joystick Y-axis

// Joystick thresholds
const int JOYSTICK_HIGH = 700;
const int JOYSTICK_LOW = 300;

// Timing constants
const unsigned long BUTTON_HOLD_TIME = 3000;  // 3 seconds in milliseconds

// Mode enum (replicated for standalone testing)
enum Mode {
  NONE,
  MOTORS,
  BUZZER,
  BOTH
};

class InputHandler {
public:
  InputHandler();

  void begin();
  Mode readJoystick();
  bool isButtonHeld();
  bool isTouched();
  void updateLED();

private:
  unsigned long pressStartTime;
  bool actionActive;
};

#endif
