#pragma once
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>  // pulls in Wire.h itself


class LcdDriver {
 public:
  LcdDriver();
  void begin();

  // ina_readings consists of [panel_current, nano power (the mcu), sensor_power, servo_power]
  // Returns 0 normally, -1 if the display was not found.
  int update(int sun_angle, float ina_readings[4]);

 private:
  void drawRow(int row, const char* label, float value);

  Adafruit_SSD1306 oled;  // built in the constructor (needs the size and the I2C bus)
  bool oled_ok = false;
  bool drawn = false;
  uint32_t last_draw = 0;
};