#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "PinConfig.h"
#include "ModeManager.h"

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
