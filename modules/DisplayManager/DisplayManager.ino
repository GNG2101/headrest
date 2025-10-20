/*
 * DisplayManager Module Test
 *
 * This sketch tests the DisplayManager module independently.
 * It cycles through displaying different modes and messages.
 *
 * Hardware Required:
 * - 16x2 LCD with I2C interface (address 0x27)
 */

#include <Wire.h>
#include "DisplayManager.h"

DisplayManager displayManager;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for serial port to connect
  }

  Serial.println("=== DisplayManager Module Test ===");

  Wire.begin();
  displayManager.begin();

  Serial.println("LCD initialized. Starting display tests...\n");
  delay(2000);
}

void loop() {
  // Test showing different modes
  Serial.println("Displaying mode: NONE");
  displayManager.showMode(NONE);
  delay(2000);

  Serial.println("Displaying mode: MOTORS");
  displayManager.showMode(MOTORS);
  delay(2000);

  Serial.println("Displaying mode: BUZZER");
  displayManager.showMode(BUZZER);
  delay(2000);

  Serial.println("Displaying mode: BOTH");
  displayManager.showMode(BOTH);
  delay(2000);

  // Test custom messages
  Serial.println("Displaying custom message (2 lines)");
  displayManager.showMessage("Hello World!", "Testing LCD");
  delay(2000);

  Serial.println("Displaying custom message (1 line)");
  displayManager.showMessage("Single Line");
  delay(2000);

  // Test clear
  Serial.println("Clearing display");
  displayManager.clear();
  delay(1000);

  // Show ready message again
  Serial.println("Showing ready message");
  displayManager.begin();
  delay(2000);

  Serial.println("\n--- Test cycle complete ---\n");
  delay(1000);
}
