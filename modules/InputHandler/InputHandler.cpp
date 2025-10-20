#include "InputHandler.h"

InputHandler::InputHandler() : pressStartTime(0), actionActive(false) {}

void InputHandler::begin() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(SW_PIN, INPUT_PULLUP);
  pinMode(TOUCH_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
}

Mode InputHandler::readJoystick() {
  int xVal = analogRead(X_PIN);
  int yVal = analogRead(Y_PIN);

  if (xVal > JOYSTICK_HIGH) {
    return MOTORS;  // Right
  } else if (xVal < JOYSTICK_LOW) {
    return BOTH;    // Left
  } else if (yVal > JOYSTICK_HIGH) {
    return BUZZER;  // Down
  } else if (yVal < JOYSTICK_LOW) {
    return NONE;    // Up
  }

  // Return invalid mode to indicate no change
  return (Mode)-1;
}

bool InputHandler::isButtonHeld() {
  int buttonState = digitalRead(BUTTON_PIN);

  if (buttonState == LOW) {
    if (pressStartTime == 0) {
      pressStartTime = millis();
    }

    if ((millis() - pressStartTime >= BUTTON_HOLD_TIME) && !actionActive) {
      actionActive = true;
      return true;
    }
  } else {
    if (actionActive) {
      actionActive = false;
    }
    pressStartTime = 0;
  }

  return false;
}

bool InputHandler::isTouched() {
  return digitalRead(TOUCH_PIN) == HIGH;
}

void InputHandler::updateLED() {
  if (isTouched()) {
    digitalWrite(LED_PIN, LOW);  // touched
  } else {
    digitalWrite(LED_PIN, HIGH); // not touched
  }
}
