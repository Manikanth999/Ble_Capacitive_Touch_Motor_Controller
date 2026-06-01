#pragma once
#include <Arduino.h>
#include "ble_handler.h"
#include "touch_handler.h"
#include "motor_controller.h"

enum class ControlSource {
  None,
  BLE,
  Touch
};

class SystemStateMachine {
public:
  void begin(BLEHandler *ble, TouchHandler *touch, MotorController *motor);
  void update();

private:
  BLEHandler *bleHandler = nullptr;
  TouchHandler *touchHandler = nullptr;
  MotorController *motorController = nullptr;
  ControlSource currentSource = ControlSource::None;
  uint8_t targetLevel = 0;
  unsigned long touchTimestamp = 0;
  void applyLevel(uint8_t level, ControlSource source);
  void applyDirection(bool forward, ControlSource source);
};
