/*
 * InputHandler Module Test
 *
 * This sketch tests the InputHandler module independently.
 * It monitors joystick, button, and touch sensor inputs.
 *
 * Hardware Required:
 * - Analog joystick (X on A0, Y on A1)
 * - Push button on pin 2
 * - Touch sensor on pin 3
 * - Built-in LED (pin 13)
 */

#include "InputHandler.h"

InputHandler inputHandler;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for serial port to connect
  }

  Serial.println("=== InputHandler Module Test ===");

  inputHandler.begin();

  Serial.println("\nTest Instructions:");
  Serial.println("- Move joystick to see mode selection");
  Serial.println("- Hold button for 3 seconds to trigger action");
  Serial.println("- Touch sensor controls LED (on when not touched)\n");
}

void loop() {
  // Update LED based on touch sensor
  inputHandler.updateLED();

  // Read and display joystick position
  static Mode lastMode = (Mode)-1;
  Mode currentMode = inputHandler.readJoystick();

  if (currentMode != (Mode)-1 && currentMode != lastMode) {
    Serial.print("Joystick Mode: ");
    switch (currentMode) {
      case NONE:
        Serial.println("NONE (Up)");
        break;
      case MOTORS:
        Serial.println("MOTORS (Right)");
        break;
      case BUZZER:
        Serial.println("BUZZER (Down)");
        break;
      case BOTH:
        Serial.println("BOTH (Left)");
        break;
    }
    lastMode = currentMode;
  }

  // Check button hold status
  static bool wasHeld = false;
  static unsigned long lastPressTime = 0;

  if (inputHandler.isButtonHeld() && !wasHeld) {
    Serial.println(">>> BUTTON HELD FOR 3 SECONDS! <<<");
    wasHeld = true;
  }

  // Display button press progress
  int buttonState = digitalRead(BUTTON_PIN);
  if (buttonState == LOW && !wasHeld) {
    unsigned long currentTime = millis();
    if (currentTime - lastPressTime > 500) {  // Print every 500ms
      Serial.println("Button pressed... (hold for 3 seconds)");
      lastPressTime = currentTime;
    }
  } else if (buttonState == HIGH) {
    wasHeld = false;
  }

  // Display touch sensor status
  static bool lastTouchState = false;
  bool touchState = inputHandler.isTouched();

  if (touchState != lastTouchState) {
    if (touchState) {
      Serial.println("Touch sensor: TOUCHED (LED OFF)");
    } else {
      Serial.println("Touch sensor: NOT TOUCHED (LED ON)");
    }
    lastTouchState = touchState;
  }

  delay(50);
}
