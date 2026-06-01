#include <Arduino.h>
#include "config.h"
#include "ble_handler.h"
#include "touch_handler.h"
#include "motor_controller.h"
#include "state_machine.h"

BLEHandler ble;
TouchHandler touch;
MotorController motor;
SystemStateMachine appState;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("BLE Controlled Smart Motor Controller starting...");

  ble.begin();
  touch.begin();
  motor.begin();
  appState.begin(&ble, &touch, &motor);
}

void loop() {
  ble.poll();
  touch.poll();
  appState.update();
}
