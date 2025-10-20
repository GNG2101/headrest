#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <Arduino.h>
#include "PinConfig.h"
#include "ModeManager.h"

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
