#pragma once
#include <Arduino.h>

class TouchHandler {
public:
  void begin();
  void poll();
  bool available() const;
  uint8_t consume();

private:
  bool eventReady = false;
  uint8_t lastLevel = 0;
  unsigned long lastDebounce = 0;
  int idleState = HIGH;
  int pressedState = LOW;
  bool pressHandled = false;
  unsigned long lastChange = 0;
};
