#pragma once
#include "config.h"
#include <ArduinoBLE.h>
#include <Arduino.h>

class BLEHandler {
public:
  void begin();
  void poll();
  bool available() const;
  uint8_t consume();
  bool connected() const;
  String status() const;
  void setState(uint8_t level);

private:
  BLEService *motorService = nullptr;
  BLEByteCharacteristic *commandChar = nullptr;
  BLEByteCharacteristic *stateChar = nullptr;
  bool isConnectedFlag = false;
  bool eventReady = false;
  uint8_t requestedLevel = 0;
};
