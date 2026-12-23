// tft.h
//
// Driver for an ILI9341 240x320 TFT over SPI (nrfx SPIM) on the micro:bit v2.
// Write-only: draws pixels, rectangles and text. No framebuffer, so it uses
// very little RAM.
//
// Default wiring (override the pin defines in tft.c if needed):
//   Vin -> 3V     GND -> GND
//   CLK -> P13    MOSI -> P15    MISO -> P14 (optional)
//   CS  -> P16    D/C  -> P12    RST  -> 3V (tied high, NOT ground)

#ifndef TFT_H
#define TFT_H

#include <stdint.h>

// Screen size in the default (portrait) orientation
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// Build an RGB565 color from 8-bit red, green and blue
#define TFT_RGB(r, g, b) \
  ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

// Common RGB565 colors
#define TFT_BLACK   0x0000
#define TFT_WHITE   0xFFFF
#define TFT_RED     0xF800
#define TFT_GREEN   0x07E0
#define TFT_BLUE    0x001F
#define TFT_YELLOW  0xFFE0
#define TFT_CYAN    0x07FF
#define TFT_MAGENTA 0xF81F
#define TFT_ORANGE 0xFD20

// Set up the GPIO pins and SPIM peripheral, then reset and initialize the
// display. Call once at startup, before any other function here.
void tft_init(void);

// Fill the whole screen with one color.
void tft_fill_screen(uint16_t color);

// Fill a rectangle with its top-left corner at (x, y). Clipped to the screen.
void tft_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                       uint16_t color);

// Draw one ASCII character (32..126) with its top-left corner at (x, y).
// scale multiplies the size: 1 = 6x8 pixels, up to 6 = 36x48 pixels.
// Draws both foreground and background pixels. A character that would not
// fit entirely on the screen is skipped.
void tft_draw_char(uint16_t x, uint16_t y, char c,
                       uint16_t fg, uint16_t bg, uint8_t scale);

// Draw a string starting at (x, y). Wraps at the right edge of the screen
// and starts a new line on '\n'.
void tft_draw_string(uint16_t x, uint16_t y, const char *s,
                         uint16_t fg, uint16_t bg, uint8_t scale);

#endif  // TFT_H
