/*
 * BuzzerController Module Test
 *
 * This sketch tests the BuzzerController module independently.
 * It plays various tones and frequencies through the buzzer.
 *
 * Hardware Required:
 * - Passive buzzer on pin 9
 */

#include "BuzzerController.h"

BuzzerController buzzerController;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for serial port to connect
  }

  Serial.println("=== BuzzerController Module Test ===");

  buzzerController.begin();

  Serial.println("\nTest will play various tones");
  Serial.println("You should hear different frequencies\n");
}

void loop() {
  // Test different frequencies
  Serial.println("Playing 1000 Hz...");
  buzzerController.playTone(1000);
  delay(1000);

  buzzerController.stop();
  delay(500);

  Serial.println("Playing 2000 Hz...");
  buzzerController.playTone(2000);
  delay(1000);

  buzzerController.stop();
  delay(500);

  Serial.println("Playing 3000 Hz...");
  buzzerController.playTone(3000);
  delay(1000);

  buzzerController.stop();
  delay(500);

  Serial.println("Playing 500 Hz...");
  buzzerController.playTone(500);
  delay(1000);

  buzzerController.stop();
  delay(500);

  // Play a simple melody
  Serial.println("Playing melody...");
  int melody[] = {262, 294, 330, 349, 392, 440, 494, 523};  // C major scale
  for (int i = 0; i < 8; i++) {
    Serial.print("Note: ");
    Serial.println(melody[i]);
    buzzerController.playTone(melody[i]);
    delay(300);
  }

  buzzerController.stop();
  Serial.println("\n--- Test cycle complete ---\n");
  delay(2000);
}
