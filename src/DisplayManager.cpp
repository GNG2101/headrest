#include "DisplayManager.h"

DisplayManager::DisplayManager() : lcd(LCD_ADDR, LCD_COLS, LCD_ROWS) {}

void DisplayManager::begin() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Mode: NONE");
}

void DisplayManager::showMode(Mode mode) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Selected Mode:");
  lcd.setCursor(0, 1);

  switch (mode) {
    case MOTORS:
      lcd.print("VIBRATION");
      break;
    case BUZZER:
      lcd.print("BUZZER");
      break;
    case BOTH:
      lcd.print("ALL");
      break;
    case NONE:
    default:
      lcd.print("NONE");
      break;
  }

  Serial.print("LCD Updated -> ");
  Serial.println((int)mode);
}

void DisplayManager::showMessage(const char* line1, const char* line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  if (line2[0] != '\0') {
    lcd.setCursor(0, 1);
    lcd.print(line2);
  }
}

void DisplayManager::clear() {
  lcd.clear();
}
