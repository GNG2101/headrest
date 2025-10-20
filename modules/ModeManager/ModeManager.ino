/*
 * ModeManager Module Test
 *
 * This sketch tests the ModeManager module independently.
 * It cycles through all modes and prints the mode strings.
 */

#include "ModeManager.h"

ModeManager modeManager;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for serial port to connect
  }

  Serial.println("=== ModeManager Module Test ===");
  Serial.println("Testing mode transitions...\n");
}

void loop() {
  // Test all modes
  Serial.println("Setting mode to NONE:");
  modeManager.setMode(NONE);
  Serial.print("Current mode: ");
  Serial.println(modeManager.getModeString());
  Serial.print("Mode enum value: ");
  Serial.println(modeManager.getMode());
  delay(2000);

  Serial.println("\nSetting mode to MOTORS:");
  modeManager.setMode(MOTORS);
  Serial.print("Current mode: ");
  Serial.println(modeManager.getModeString());
  Serial.print("Mode enum value: ");
  Serial.println(modeManager.getMode());
  delay(2000);

  Serial.println("\nSetting mode to BUZZER:");
  modeManager.setMode(BUZZER);
  Serial.print("Current mode: ");
  Serial.println(modeManager.getModeString());
  Serial.print("Mode enum value: ");
  Serial.println(modeManager.getMode());
  delay(2000);

  Serial.println("\nSetting mode to BOTH:");
  modeManager.setMode(BOTH);
  Serial.print("Current mode: ");
  Serial.println(modeManager.getModeString());
  Serial.print("Mode enum value: ");
  Serial.println(modeManager.getMode());
  delay(2000);

  Serial.println("\n--- Test cycle complete ---\n");
  delay(2000);
}
