#include "motor_controller.h"
#include "config.h"

void MotorController::begin() {
  pinMode(MOTOR_PWM_PIN, OUTPUT);
  pinMode(MOTOR_IN1_PIN, OUTPUT);
  pinMode(MOTOR_IN2_PIN, OUTPUT);
  pinMode(MOTOR_STBY_PIN, OUTPUT);

  digitalWrite(MOTOR_STBY_PIN, HIGH);
  stop();
}

void MotorController::setSpeedLevel(uint8_t level) {
  if (level >= SPEED_LEVEL_COUNT) {
    level = SPEED_LEVEL_COUNT - 1;
  }

  currentLevel = level;
  if (level == 0) {
    stop();
    return;
  }

  running = true;
  if (directionForward) {
    digitalWrite(MOTOR_IN1_PIN, HIGH);
    digitalWrite(MOTOR_IN2_PIN, LOW);
  } else {
    digitalWrite(MOTOR_IN1_PIN, LOW);
    digitalWrite(MOTOR_IN2_PIN, HIGH);
  }
  analogWrite(MOTOR_PWM_PIN, SPEED_LEVEL_PWM[level]);
}

void MotorController::stop() {
  running = false;
  digitalWrite(MOTOR_IN1_PIN, LOW);
  digitalWrite(MOTOR_IN2_PIN, LOW);
  analogWrite(MOTOR_PWM_PIN, 0);
}

uint8_t MotorController::getSpeedLevel() const {
  return currentLevel;
}

bool MotorController::isRunning() const {
  return running;
}

void MotorController::setDirection(bool forward) {
  directionForward = forward;
  if (running) {
    if (directionForward) {
      digitalWrite(MOTOR_IN1_PIN, HIGH);
      digitalWrite(MOTOR_IN2_PIN, LOW);
    } else {
      digitalWrite(MOTOR_IN1_PIN, LOW);
      digitalWrite(MOTOR_IN2_PIN, HIGH);
    }
  }
}

void MotorController::toggleDirection() {
  setDirection(!directionForward);
}

bool MotorController::getDirection() const {
  return directionForward;
}
