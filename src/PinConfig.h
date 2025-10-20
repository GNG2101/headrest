#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

// I2C Addresses
#define TCA_ADDR 0x70
#define LCD_ADDR 0x27

// Digital pins
const int BUTTON_PIN = 2;     // main hold button
const int TOUCH_PIN = 3;      // touch sensor input
const int SW_PIN = 8;         // joystick push button (optional)
const int BUZZER_PIN = 9;     // passive buzzer signal pin
const int LED_PIN = 13;       // built-in LED

// Analog pins
const int X_PIN = A0;         // joystick X-axis
const int Y_PIN = A1;         // joystick Y-axis

// Joystick thresholds
const int JOYSTICK_HIGH = 700;
const int JOYSTICK_LOW = 300;

// Timing constants
const unsigned long BUTTON_HOLD_TIME = 3000;  // 3 seconds in milliseconds

// LCD dimensions
const int LCD_COLS = 16;
const int LCD_ROWS = 2;

#endif
