/*
 * HapticController Module Test
 *
 * This sketch tests the HapticController module independently.
 * It ramps intensity up and down on both DRV2605 motors.
 *
 * Hardware Required:
 * - 2x DRV2605L haptic motor drivers
 * - TCA9548A I2C multiplexer
 * - LRA motors connected to DRV2605L boards
 */

#include <Wire.h>
#include "HapticController.h"

HapticController hapticController;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for serial port to connect
  }

  Serial.println("=== HapticController Module Test ===");

  Wire.begin();
  hapticController.begin();

  Serial.println("\nTest will cycle intensity from 0 to 255 and back");
  Serial.println("You should feel the motors vibrate with varying intensity\n");
}

void loop() {
  // Ramp up intensity
  Serial.println("Ramping UP intensity...");
  for (int i = 0; i <= 255; i += 15) {
    Serial.print("Intensity: ");
    Serial.println(i);
    hapticController.setIntensity(i);
    delay(200);
  }

  delay(500);

  // Ramp down intensity
  Serial.println("Ramping DOWN intensity...");
  for (int i = 255; i >= 0; i -= 15) {
    Serial.print("Intensity: ");
    Serial.println(i);
    hapticController.setIntensity(i);
    delay(200);
  }

  // Stop all motors
  Serial.println("Stopping all motors...");
  hapticController.stopAll();

  Serial.println("\n--- Test cycle complete ---\n");
  delay(3000);
}
