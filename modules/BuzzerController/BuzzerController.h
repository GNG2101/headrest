#ifndef BUZZER_CONTROLLER_H
#define BUZZER_CONTROLLER_H

#include <Arduino.h>

// Pin definition
const int BUZZER_PIN = 9;  // passive buzzer signal pin

class BuzzerController {
public:
  BuzzerController() {}

  void begin() {
    pinMode(BUZZER_PIN, OUTPUT);
    noTone(BUZZER_PIN);
  }

  void playTone(int frequency) {
    tone(BUZZER_PIN, frequency);
  }

  void stop() {
    noTone(BUZZER_PIN);
  }
};

#endif
