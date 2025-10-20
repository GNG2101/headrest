#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

// LCD I2C Address and dimensions
#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2

// Mode enum (replicated for standalone testing)
enum Mode {
  NONE,
  MOTORS,
  BUZZER,
  BOTH
};

class DisplayManager {
public:
  DisplayManager();

  void begin();
  void showMode(Mode mode);
  void showMessage(const char* line1, const char* line2 = "");
  void clear();

private:
  LiquidCrystal_I2C lcd;
};

#endif
