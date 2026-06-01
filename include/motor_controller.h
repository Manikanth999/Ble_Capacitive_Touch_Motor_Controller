#pragma once
#include <Arduino.h>

class MotorController {
public:
  void begin();
  void setSpeedLevel(uint8_t level);
  void stop();
  uint8_t getSpeedLevel() const;
  bool isRunning() const;
  void setDirection(bool forward);
  void toggleDirection();
  bool getDirection() const;

private:
  uint8_t currentLevel = 0;
  bool running = false;
  bool directionForward = true;
};
