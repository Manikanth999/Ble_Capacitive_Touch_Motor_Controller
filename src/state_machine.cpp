#include "state_machine.h"
#include "config.h"

void SystemStateMachine::begin(BLEHandler *ble, TouchHandler *touch, MotorController *motor) {
  bleHandler = ble;
  touchHandler = touch;
  motorController = motor;
  currentSource = ControlSource::None;
  targetLevel = 0;
  touchTimestamp = 0;
  applyLevel(0, ControlSource::None);
}

void SystemStateMachine::update() {
  if (touchHandler && touchHandler->available()) {
    uint8_t level = touchHandler->consume();
    touchTimestamp = millis();
    // If system is idle, first touch should start at a high/default level
    if (targetLevel == 0) {
      const uint8_t INITIAL_TOUCH_LEVEL = 4; // start at level 4 on first touch
      applyLevel(INITIAL_TOUCH_LEVEL, ControlSource::Touch);
    } else {
      applyLevel(level, ControlSource::Touch);
    }
  } else if (bleHandler && bleHandler->available()) {
    uint8_t level = bleHandler->consume();
    // Special BLE command values reserved for direction control:
    // 0xF0 => set forward, 0xF1 => set reverse
    if (level == 0xF0) {
      applyDirection(true, ControlSource::BLE);
    } else if (level == 0xF1) {
      applyDirection(false, ControlSource::BLE);
    } else {
      if (millis() - touchTimestamp > TOUCH_PRIORITY_TIMEOUT_MS) {
        applyLevel(level, ControlSource::BLE);
      } else {
        Serial.println("Touch active, BLE event ignored");
      }
    }
  }
}

void SystemStateMachine::applyLevel(uint8_t level, ControlSource source) {
  if (!motorController) {
    return;
  }

  targetLevel = level;
  currentSource = source;

  if (level == 0) {
    motorController->stop();
  } else {
    motorController->setSpeedLevel(level);
  }

  // Notify BLE central of new state (if available)
  if (bleHandler) {
    bleHandler->setState(level);
  }

  Serial.print("Applied level ");
  Serial.print(level);
  Serial.print(" via ");
  Serial.println(source == ControlSource::Touch ? "TOUCH" : source == ControlSource::BLE ? "BLE" : "NONE");
}

void SystemStateMachine::applyDirection(bool forward, ControlSource source) {
  if (!motorController) {
    return;
  }

  motorController->setDirection(forward);
  Serial.print("Applied direction ");
  Serial.print(forward ? "FORWARD" : "REVERSE");
  Serial.print(" via ");
  Serial.println(source == ControlSource::BLE ? "BLE" : "TOUCH");
}
