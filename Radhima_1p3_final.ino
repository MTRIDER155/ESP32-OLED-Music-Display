// ============================================================
// Radhima GIF animation - ported to a 1.3" 128x64 I2C OLED
// Original sketch by mt creations (Adafruit_SSD1306 version).
// This version uses U8g2 so it works on SH1106 (most 1.3") or SSD1306.
//
// animation.h (the original frame data, 222 frames, 128x64) is included in this folder.
//
// Wiring: VCC -> 3.3V, GND -> GND, SDA -> GPIO 21, SCL -> GPIO 22
// ===========================================================

#include <Wire.h>
#include <U8g2lib.h>
#include "animation.h"

// ---- SETTINGS: change these if the screen stays blank ----
#define OLED_CONTROLLER_SH1106   1    // 1 = SH1106 (most 1.3"), 0 = SSD1306
#define OLED_I2C_ADDR            0x3C // try 0x3D if blank
#define PIN_SDA                  21
#define PIN_SCL                  22
// -----------------------------------------------------------

#if OLED_CONTROLLER_SH1106
U8G2_SH1106_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);
#else
U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);
#endif

void playGIF(const AnimatedGIF* gif) {
  // Center the animation if it is smaller than the screen
  int offX = (128 - (int)gif->width) / 2;
  int offY = (64 - (int)gif->height) / 2;
  if (offX < 0) offX = 0;
  if (offY < 0) offY = 0;

  for (uint16_t frame = 0; frame < gif->frame_count; frame++) {
    display.clearBuffer();

    for (uint16_t y = 0; y < gif->height; y++) {
      for (uint16_t x = 0; x < gif->width; x++) {
        uint16_t byteIndex = y * ((gif->width + 7) / 8) + (x / 8);
        uint8_t bitIndex = 7 - (x % 8);

        uint8_t b = pgm_read_byte(&(gif->frames[frame][byteIndex]));

        if (b & (1 << bitIndex)) {
          display.drawPixel(x + offX, y + offY);
        }
      }
    }

    display.sendBuffer();
    delay(gif->delays[frame]);
  }
}

void setup() {
  Wire.begin(PIN_SDA, PIN_SCL);
  display.setI2CAddress(OLED_I2C_ADDR * 2); // U8g2 wants the 8-bit address
  display.begin();
  display.setContrast(255);
}

void loop() {
  playGIF(&Radhima_gif);
}
