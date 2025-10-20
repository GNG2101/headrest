#ifndef HAPTIC_CONTROLLER_H
#define HAPTIC_CONTROLLER_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_DRV2605.h>
#include "PinConfig.h"

class HapticController {
public:
  HapticController();

  void begin();
  void setIntensity(uint8_t intensity);
  void stopAll();

private:
  Adafruit_DRV2605 drv1;
  Adafruit_DRV2605 drv2;

  void tcaSelect(uint8_t channel);
};

#endif
