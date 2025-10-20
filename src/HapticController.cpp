#include "HapticController.h"

HapticController::HapticController() {}

void HapticController::begin() {
  Serial.println("Initializing DRV2605L boards...");

  // Initialize DRV board 1
  tcaSelect(0);
  drv1.begin();
  drv1.selectLibrary(1);
  drv1.useLRA();
  drv1.setMode(DRV2605_MODE_REALTIME);

  // Initialize DRV board 2
  tcaSelect(1);
  drv2.begin();
  drv2.selectLibrary(1);
  drv2.useLRA();
  drv2.setMode(DRV2605_MODE_REALTIME);

  Serial.println("DRV2605L boards initialized.");
}

void HapticController::setIntensity(uint8_t intensity) {
  tcaSelect(0);
  drv1.setRealtimeValue(intensity);

  tcaSelect(1);
  drv2.setRealtimeValue(intensity);
}

void HapticController::stopAll() {
  tcaSelect(0);
  drv1.setRealtimeValue(0);

  tcaSelect(1);
  drv2.setRealtimeValue(0);
}

void HapticController::tcaSelect(uint8_t channel) {
  Wire.beginTransmission(TCA_ADDR);
  Wire.write(1 << channel);
  Wire.endTransmission();
  delay(2);
}
