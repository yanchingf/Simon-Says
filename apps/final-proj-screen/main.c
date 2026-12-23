// Example app using the ILI9341 driver

#include <stdio.h>

#include "nrf_delay.h"

#include "tft.h"

int main(void) {
  printf("Board started!\n");

  tft_init();

  // White background, big black text, centered
  tft_fill_screen(TFT_WHITE);
  // scale 6 = 36 px per character: "Simon" is 180 px wide, "Says" is 144 px
  tft_draw_string(30, 110, "Simon", TFT_BLACK, TFT_WHITE, 6);
  tft_draw_string(48, 164, "Say", TFT_BLACK, TFT_WHITE, 6);

  // loop forever
  while (1) {
    tft_draw_string(30, 110, "Simon", TFT_BLACK, TFT_WHITE, 6);
    tft_draw_string(48, 164, "Say", TFT_BLACK, TFT_WHITE, 6);
    tft_fill_screen(TFT_WHITE);
    nrf_delay_ms(1000);
  }
}