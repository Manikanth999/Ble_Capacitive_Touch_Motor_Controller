#include "display_oled.h"

void DisplayOLED::begin() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    return;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.display();
  textLine1 = "Starting...";
  textLine2 = "";
  textLine3 = "";
  textLine4 = "";
  lastUpdate = 0;
}

void DisplayOLED::update() {
  unsigned long now = millis();
  if (now - lastUpdate < DISPLAY_UPDATE_MS) {
    return;
  }
  lastUpdate = now;

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(textLine1);
  display.println(textLine2);
  display.println(textLine3);
  display.println(textLine4);
  display.display();
}

void DisplayOLED::setStatus(const String &line1, const String &line2, const String &line3, const String &line4) {
  textLine1 = line1;
  textLine2 = line2;
  textLine3 = line3;
  textLine4 = line4;
}
