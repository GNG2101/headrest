#include "ModeManager.h"

ModeManager::ModeManager() : currentMode(NONE) {}

void ModeManager::setMode(Mode newMode) {
  currentMode = newMode;
  Serial.print("Mode selected: ");
  Serial.println(getModeString());
}

Mode ModeManager::getMode() const {
  return currentMode;
}

const char* ModeManager::getModeString() const {
  switch (currentMode) {
    case MOTORS: return "VIBRATION";
    case BUZZER: return "BUZZER";
    case BOTH:   return "ALL";
    case NONE:
    default:     return "NONE";
  }
}
