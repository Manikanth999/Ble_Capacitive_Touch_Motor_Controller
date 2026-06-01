#include "touch_handler.h"
#include "config.h"

void TouchHandler::begin() {
  pinMode(TOUCH_PIN, INPUT_PULLUP);
  eventReady = false;
  lastLevel = 0;
  lastDebounce = 0;
  // Determine sensor idle/active polarity to avoid inverted behavior
  idleState = digitalRead(TOUCH_PIN);
  pressedState = (idleState == HIGH) ? LOW : HIGH;
  pressHandled = false;
  lastChange = millis();
}

void TouchHandler::poll() {
  int state = digitalRead(TOUCH_PIN);
  unsigned long now = millis();

  // Detect changes and debounce
  if (state != idleState && !pressHandled) {
    // possible press
    if (now - lastChange > 300) {
      // confirmed press
      lastChange = now;
      pressHandled = true;
      lastLevel = (lastLevel + 1) % SPEED_LEVEL_COUNT;
      eventReady = true;
    }
  } else if (state == idleState) {
    // release, ready for next press
    pressHandled = false;
    lastChange = now;
  }
}

bool TouchHandler::available() const {
  return eventReady;
}

uint8_t TouchHandler::consume() {
  eventReady = false;
  return lastLevel;
}
