// Capacitive Touch app
//
// Use capacitance to detect touch on the microbit logo pad

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "app_timer.h"
#include "nrf_delay.h"
#include "nrfx_gpiote.h"

#include "microbit_v2.h"
#include "button.h"

int main(void) {
  pushbuttons_init();

  while (1) {

      pushbutton0_state();
      pushbutton1_state();
      pushbutton2_state();
      pushbutton3_state();
      pushbutton4_state();

      printf("\n");

      nrf_delay_ms(2000);
  }
}

