#ifndef MODE_MANAGER_H
#define MODE_MANAGER_H

#include <Arduino.h>

enum Mode {
  NONE,
  MOTORS,
  BUZZER,
  BOTH
};

class ModeManager {
public:
  ModeManager();

  void setMode(Mode newMode);
  Mode getMode() const;
  const char* getModeString() const;

private:
  Mode currentMode;
};

#endif
