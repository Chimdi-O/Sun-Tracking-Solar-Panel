// lcd_driver.cpp - 128x64 I2C OLED (SSD1306) for the tracker. See lcd_driver.h.
#include "lcd_driver.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

static const int kWidth = 128;
static const int kHeight = 64;          // 32 for a 128x32 module (fewer rows fit, see update())
static const uint8_t kAddress = 0x3C;   // 7-bit I2C address; some modules are 0x3D
static const int kCols = 21;            // 128 px / 6 px per character at text size 1
static const int kRowPx = 12;           // vertical spacing between rows
static const uint32_t kRedrawMs = 250;  // update() is called far more often than the screen needs

static Adafruit_SSD1306 oled(kWidth, kHeight, &Wire, -1);  // -1 = no reset pin
static bool oled_ok = false;

// Writes one full-width row, padded with spaces. The text is drawn with an
// opaque background, so every character cell repaints its own pixels and
// whatever was there before is overwritten.
void LcdDriver::drawRow(int row, const char* label, float value) {
  char num[16];
  if (isnan(value)) {
    snprintf(num, sizeof num, "nan");
  } else {
    if (value > 99999.0f) value = 99999.0f;   // keeps value * 100 inside a 32-bit long
    if (value < -99999.0f) value = -99999.0f;
    long h = lroundf(value * 100.0f);         // value in whole hundredths
    const char* sign = (h < 0) ? "-" : "";
    if (h < 0) h = -h;
    snprintf(num, sizeof num, "%s%ld.%02ld", sign, h / 100, h % 100);
  }

  // label on the left, number right-aligned, full 21 columns so old text is overwritten
  char line[kCols + 1];
  snprintf(line, sizeof line, "%-10s%*s", label, kCols - 10, num);
  oled.setCursor(0, row * kRowPx);
  oled.print(line);
}
LcdDriver::LcdDriver() {}

void LcdDriver::begin() {
  oled_ok = oled.begin(SSD1306_SWITCHCAPVCC, kAddress);  // false = no answer at that address
  if (!oled_ok) return;

  oled.clearDisplay();  // once: wipes the Adafruit logo that begin() leaves in the buffer
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);  // white on black, opaque
  oled.display();
}

// Returns 0 normally, -1 if the display was not found.
int LcdDriver::update(int sun_angle, float ina_readings[4]) {
  if (!oled_ok) {
    Serial.println("FAIL!");
    return -1;
  }

  static uint32_t last_draw = 0;
  static bool drawn = false;
  const uint32_t now = millis();
  if (drawn && now - last_draw < kRedrawMs) return 0;
  drawn = true;
  last_draw = now;

  // Drawing only changes the library's RAM copy of the screen; display() sends it.
  drawRow(0, "Sun angle", sun_angle);
  drawRow(1, "Panel", ina_readings[0]);
  drawRow(2, "MCU", ina_readings[1]);

  oled.display();
  Serial.println("hit!");
  return 0;
}