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

#define DEVICE_ID 0x15  //central microbit
#define PROJECT_ID 0x43

//static game_actions_send_uint8 = 0b00000000;

// #define BUTTON_SIMON_SAYS EDGE_P0
// #define BUTTON_SIMON_DOESNT_SAY EDGE_P1
// #define BUTTON_UP EDGE_P2
// #define BUTTON_JUMPING_JACK EDGE_P3
// #define BUTTON_JAZZ_HANDS EDGE_P4

// #define BUTTON_UP EDGE_P12
// #define BUTTON_DOWN 0x13

typedef struct {
  bool ACTION_NONE;
  bool ACTION_UP;
  bool ACTION_RIGHT;
  bool ACTION_JUMPING_JACK;
  bool ACTION_JAZZ_HANDS;
  bool ACTION_PUNCH;
} game_actions_t;

typedef struct {
  bool button0;
  bool button1;
  bool button2;
  bool button3;
  bool button4;
} bools_buttons;

typedef struct {
  uint8_t return1;
  uint8_t return2;
} two_player;


// typedef struct {
//   bool SIMON_BUTTON_ON;
  
// } game_actions_t;

game_actions_t read_buttons();     // read what the Simon presses
uint8_t grab_arr_actions();
void buttons_init();
bool simonSays();
uint8_t read_from_wristband();
bool simonDoesntSay();
void poll_simon_says(void);

//getters and setters
bool setSimonSays(bool set);
bool setSimonDoesnt(bool set);
bools_buttons getButtonReadings();
bool getMode();
bool setMode(bool set);


void resetButtonReadings();
two_player read_from_wristband_two_player();