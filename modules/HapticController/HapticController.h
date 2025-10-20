#ifndef HAPTIC_CONTROLLER_H
#define HAPTIC_CONTROLLER_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_DRV2605.h>

// I2C Address for TCA9548A multiplexer
#define TCA_ADDR 0x70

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
