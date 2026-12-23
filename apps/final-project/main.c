// I2C accelerometer/magnetometer app
//
// Read from I2C accelerometer/magnetometer on the Microbit

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>

#include "nrf_delay.h"
#include "nrf_twi_mngr.h"

#include "microbit_v2.h"
#include "lsm6dso.h"
#include "app_timer.h"
#include <time.h>

#include "game_funcs.c"
#include "central_controller.c"
#include "radio.h"

// Global variables
NRF_TWI_MNGR_DEF(twi_mngr_instance, 1, 1);
APP_TIMER_DEF(my_timer);

game_actions_t actions = {true, false, false, false, false, false, false};
static uint8_t score_count_player_one = 0;
static uint8_t score_count_player_two = 0;

int main(void) {
  printf("Board started!\n");
  radio_init();

  //GRAB ACC DEVICE IDS OF OUR MICROBIT, MAP THEM INTO HERE
  if (DEVICE_ID == 0x00){
    start_game_central();
  }
  else{
    start_game_imu();
  }
}


