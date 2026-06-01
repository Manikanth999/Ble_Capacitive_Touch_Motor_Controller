#pragma once
#include "config.h"
#include <Arduino.h>
#include <Adafruit_SSD1306.h>

class DisplayOLED {
public:
  void begin();
  void update();
  void setStatus(const String &line1, const String &line2, const String &line3, const String &line4);

private:
  Adafruit_SSD1306 display = Adafruit_SSD1306(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET_PIN);
  String textLine1;
  String textLine2;
  String textLine3;
  String textLine4;
  unsigned long lastUpdate = 0;
};
