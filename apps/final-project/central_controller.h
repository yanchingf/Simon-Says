#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "nrf.h"
#include "nrf_delay.h"
#include "nrf_gpio.h"
#include "nrf_twi_mngr.h"
#include "app_timer.h"
#include "microbit_v2.h"

#include "lsm6dso.h"
#include "game_funcs.h"
#include "radio.h"


// typedef struct {
//   bool SIMON_BUTTON_ON;
  
// } game_actions_t;

read_buttons();     // read what the Simon presses