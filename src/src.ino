#include <Wire.h>
#include "ModeManager.h"
#include "HapticController.h"
#include "DisplayManager.h"
#include "InputHandler.h"
#include "BuzzerController.h"

// Module instances
ModeManager modeManager;
HapticController hapticController;
DisplayManager displayManager;
InputHandler inputHandler;
BuzzerController buzzerController;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Initialize all modules
  displayManager.begin();
  inputHandler.begin();
  buzzerController.begin();
  hapticController.begin();

  Serial.println("Ready! Move joystick once to set mode, then hold button 3s.");
}

void loop() {
  // Update LED based on touch sensor
  inputHandler.updateLED();

  // Read joystick for mode selection
  Mode newMode = inputHandler.readJoystick();
  if (newMode != (Mode)-1 && newMode != modeManager.getMode()) {
    modeManager.setMode(newMode);
    displayManager.showMode(newMode);
  }

  // Check if button is held for 3 seconds
  if (inputHandler.isButtonHeld()) {
    Serial.println("Button held 3s — activating current mode...");
    activateMode(modeManager.getMode());
  }

  // Check if button is released to stop outputs
  static bool wasActive = false;
  if (!inputHandler.isButtonHeld() && wasActive) {
    Serial.println("Button released — stopping all outputs.");
    stopAllOutputs();
    wasActive = false;
  } else if (inputHandler.isButtonHeld()) {
    wasActive = true;
  }

  delay(20);
}

void activateMode(Mode mode) {
  switch (mode) {
    case MOTORS:
      Serial.println("Activating motors...");
      hapticController.setIntensity(127);
      break;
    case BUZZER:
      Serial.println("Activating passive buzzer...");
      buzzerController.playTone(2000);
      break;
    case BOTH:
      Serial.println("Activating motors + buzzer...");
      hapticController.setIntensity(127);
      buzzerController.playTone(2000);
      break;
    case NONE:
    default:
      Serial.println("No mode selected.");
      break;
  }
}

void stopAllOutputs() {
  hapticController.stopAll();
  buzzerController.stop();
}