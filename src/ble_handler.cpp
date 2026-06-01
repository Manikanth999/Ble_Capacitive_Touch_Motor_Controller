#include "ble_handler.h"

void BLEHandler::begin() {
  if (!BLE.begin()) {
    Serial.println("Failed to initialize BLE");
    return;
  }

  motorService = new BLEService("180A");
  commandChar = new BLEByteCharacteristic("2A56", BLEWrite);
  stateChar = new BLEByteCharacteristic("2A57", BLERead | BLENotify);

  BLE.setLocalName("Motor");
  BLE.setAdvertisedService(*motorService);
  motorService->addCharacteristic(*commandChar);
  motorService->addCharacteristic(*stateChar);
  BLE.addService(*motorService);

  commandChar->writeValue((uint8_t)0);
  stateChar->writeValue((uint8_t)0);

  BLE.advertise();
  Serial.println("BLE advertising started");
}

void BLEHandler::setState(uint8_t level) {
  if (stateChar) {
    stateChar->writeValue(level);
  }
}

void BLEHandler::poll() {
  BLEDevice central = BLE.central();

  if (central) {
    if (!isConnectedFlag) {
      isConnectedFlag = true;
      Serial.print("BLE connected: ");
      Serial.println(central.address());
    }

    if (commandChar->written()) {
      uint8_t value = commandChar->value();
      if (value < SPEED_LEVEL_COUNT) {
        requestedLevel = value;
        eventReady = true;
        Serial.print("BLE requested level: ");
        Serial.println(value);
      }
    }

    if (!central.connected()) {
      isConnectedFlag = false;
      Serial.println("BLE disconnected");
    }
  }
}

bool BLEHandler::available() const {
  return eventReady;
}

uint8_t BLEHandler::consume() {
  eventReady = false;
  return requestedLevel;
}

bool BLEHandler::connected() const {
  return isConnectedFlag;
}

String BLEHandler::status() const {
  return isConnectedFlag ? "BLE Connected" : "BLE Idle";
}
