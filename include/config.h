#pragma once

#include <Arduino.h>

// Motor driver pins
constexpr int MOTOR_PWM_PIN = 3;
constexpr int MOTOR_IN1_PIN = 5;
constexpr int MOTOR_IN2_PIN = 6;
constexpr int MOTOR_STBY_PIN = 9;

// Touch sensor pin (TTP223)
constexpr int TOUCH_PIN = 2;

// OLED display configuration
constexpr int OLED_RESET_PIN = -1;
constexpr int OLED_WIDTH = 128;
constexpr int OLED_HEIGHT = 64;

// Speed level mapping: 0..5
constexpr int SPEED_LEVEL_COUNT = 6;
constexpr uint8_t SPEED_LEVEL_PWM[SPEED_LEVEL_COUNT] = {0, 64, 128, 192, 255, 255};

// Timeout used to prefer touch control over BLE when both send events
constexpr unsigned long TOUCH_PRIORITY_TIMEOUT_MS = 2000UL;

// Idle display update interval
constexpr unsigned long DISPLAY_UPDATE_MS = 200UL;
