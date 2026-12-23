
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
#include <time.h>

#define DEVICE_ID 0x00  //central microbit

static game_actions_send_uint8 = 0b00000000;
bool simon_pressed = false;

#define BUTTON_SIMON 0x01
#define BUTTON_UP 0x00     //these should be pin numbers corresp to controller's possible actions
// #define BUTTON_DOWN 0x01
// #define BUTTON_RIGHT 0x02
// #define BUTTON_LEFT 0x03
// #define BUTTON_JJ 0x04
// #define BUTTON_JH 0x05



game_actions_t read_buttons(){    //reads the buttons
    for (int i = 0; i < 500; i++){
        //CHECK ALL PINS W SET OF IFS TO SEE IF LOW AT THIS POINT, AFTER we check is SIMON pressed
        //ALSO throw in a 1 into the correspoding position of our uint8t thing
        if (nrf_gpio_pin_read(BUTTON_UP) == 0){
            game_actions_send_uint8 |= 1 << 7;
        }
        if (nrf_gpio_pin_read(BUTTON_SIMON)){
            simon_pressed = true;
        }
        //... for all the buttons
        nrf_delay_ms(10);     //ENSURE WHOEVERS DOING IT PRESSES BUTTON DOWN FOR MORE THAN 10 ms
    }
    if (!simon_pressed){
        game_actions_send_uint8 = 0b10000000;     //NOTE: 0b1 means ACTION_NONE is set
    }
    //for now, for testing, can just say we have only action UP set (simon button isnt pressed)
    game_actions_t testArrActions = {.ACTION_NONE = false, .ACTION_UP = true};
    return testArrActions;
}

void start_game_central(){
    while(1){
        //FLASH GREEN LED: START PRESSING ON CONTROLLER SIMON
        game_actions_t arrRead = read_buttons();
        const bool flags[7] = {arrRead.ACTION_NONE, arrRead.ACTION_UP, arrRead.ACTION_DOWN,
        arrRead.ACTION_RIGHT, arrRead.ACTION_LEFT, arrRead.ACTION_JUMPING_JACK, arrRead.ACTION_JAZZ_HANDS};
        uint8_t actionsInt = 0b00000000;
        
        for (int i = 0; i <= 6; i++){
        if (flags[i]) {
            actionsInt |= (1U << (7 - i));   //put 1 in the right spot
        }
        }

        //send to all four wristband imus
        radio_send_arr_actions(0x01, actionsInt);
        radio_send_arr_actions(0x02, actionsInt);
        radio_send_arr_actions(0x03, actionsInt);
        radio_send_arr_actions(0x04, actionsInt);

        // variable we can use to receive/send radio

        //NEED to receive these properly. stagger the sending by each device 
        uint8_t result = radio_receive_actions(0x00);
        
        if ((result && 0b11100000 == 0x01) || (result && 0b11100000 == 0x02)){    //either hand does the action properly
        if (result && 0b00000011 == 0){
            score_count_player_one += 2;
        }
        else if (result && 0b00000011 == 1){
            score_count_player_one += 1;
        }
        else if (result && 0b00000011 == 0){
            score_count_player_one += 0;
        }
        }
        else if ((result && 0b11100000 == 0x03) || (result && 0b11100000 == 0x04)){    //either hand does the action properly
        if (result && 0b00000011 == 0){
            score_count_player_two += 2;
        }
        else if (result && 0b00000011 == 1){
            score_count_player_two += 1;
        }
        else if (result && 0b00000011 == 0){
            score_count_player_two += 0;
        }
        }


    }
}


// void start_game(void) {
//     game_actions_t arrRead = read_buttons();
//     //send over the game_actions_t array
//     radio_init();
//     //FILL UP the uint8_t of bits for which indices are true (which actions are correct); up to wristband microcontrollers to read
//     radio_send_arr_actions()
// }