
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
#include "control.h"
#include "radio.h"
#include "buttons.h"

#include <time.h>
bool simon_says = false;
bool simon_doesnt_say = false;
bools_buttons buttonThing = {.button0 = false, .button1 = false, .button2 = false, .button3 = false, .button4 = false};
bool mode = false;

    //these should be pin numbers corresp to controller's possible actions
// #define BUTTON_DOWN 0x01
// #define BUTTON_RIGHT 0x02
// #define BUTTON_LEFT 0x03
// #define BUTTON_JJ 0x04
// #define BUTTON_JH 0x05



// void buttons_init(void){
//     nrf_gpio_cfg_input(BUTTON_UP, NRF_GPIO_PIN_PULLDOWN);
//     nrf_gpio_cfg_input(BUTTON_JUMPING_JACK, NRF_GPIO_PIN_PULLDOWN);
//     nrf_gpio_cfg_input(BUTTON_SIMON_SAYS, NRF_GPIO_PIN_PULLDOWN);
//     nrf_gpio_cfg_input(BUTTON_SIMON_DOESNT_SAY, NRF_GPIO_PIN_PULLDOWN);
//     nrf_gpio_cfg_input(BUTTON_JAZZ_HANDS, NRF_GPIO_PIN_PULLDOWN);

// }


void poll_simon_says(void){
    //printf("POLL \n");
    if(pushbutton5_state() == false){
        simon_says = false;    
        //printf("are we simon said nada \n");
    }
    else if (pushbutton5_state() == true){
        simon_says = true;
        printf("are we here simon said \n");
    }

    if(pushbutton6_state() == false){
        simon_doesnt_say = false;
        //printf("are we simon said nada \n");
    }

    else if (pushbutton6_state() == true){
        simon_doesnt_say = true;
        printf("are we here simon didnt say \n");
    }
}


uint8_t read_from_wristband(void) {
  bool isAvail = false;
  bool myPacket = false;
  uint8_t receivedPkt[127] = {0};
  uint8_t received = 0;

  //prevent inf loop / end game...
  int count = 0;

    while ((!isAvail || !myPacket) && count < 5000){
    isAvail = packet_available();
    if (isAvail){
        get_packet(receivedPkt);
        if (receivedPkt[24] == 0x43 && receivedPkt[25] ==0x43 && receivedPkt[26] ==0x43 && receivedPkt[27] == 0x15 && receivedPkt[28] <= 2){
            printf("GOT RESULT: %d\n", receivedPkt[28]);
            received = receivedPkt[28];
            myPacket = true;   //GOT MY PACKET!! STOP WHILE
            return received; 
        }
    }
    nrf_delay_ms(1);    //hold off till we get Simon's packet
    count++;
  }

  return 3;

}

two_player read_from_wristband_two_player(void) {
  bool isAvail = false;
  bool myPacket = false;

  uint8_t numPacketsReceived = 0;
  uint8_t receivedPkt[127] = {0};
  uint8_t received = 0;

  two_player playerResults = {.return1 = 3, .return2 = 3};

  //prevent inf loop / end game...
  int count = 0;

    while ((numPacketsReceived < 2) && count < 10000){  //when i get to two valid packets, good to get out
    isAvail = packet_available();
    if (isAvail){
        get_packet(receivedPkt);
        if (receivedPkt[24] == 0x43 && receivedPkt[25] ==0x43 && receivedPkt[26] ==0x43 && receivedPkt[27] == 0x15 && receivedPkt[28] <= 2){
            printf("GOT RESULT: %d\n", receivedPkt[28]);
            received = receivedPkt[28];
            myPacket = true;   //GOT MY PACKET!! STOP WHILE
            if (numPacketsReceived == 0){    //first packet being sent to me (central microcontroller)
                playerResults.return1 = received;
            }
            else if (numPacketsReceived == 1){
                playerResults.return2 = received;
            }
            numPacketsReceived++;
            if (numPacketsReceived == 2){
                return playerResults; 
            }
        }
    }
    nrf_delay_ms(1); 
    count++;
  }


  return playerResults;

}

game_actions_t read_buttons(){    //reads the buttons
    bool buttonRead = false;
    game_actions_t testArrActions = {.ACTION_NONE = false, .ACTION_UP = false, .ACTION_RIGHT = false, .ACTION_JUMPING_JACK = false, .ACTION_JAZZ_HANDS = false,
    .ACTION_PUNCH = false};
    if (simon_doesnt_say == true){
        //for (int i = 0; i < 300; i++){
        //    nrf_delay_ms(10);
        //}
        testArrActions.ACTION_NONE = true;
        //return testArrActions;
        printf("test arr NONE bc simon didnt say \n");
    }
    for (int i = 0; i < 300; i++){
        //printf("are we here \n");

        //printf("button reading %lu \n ", (unsigned long)(nrf_gpio_pin_read(BUTTON_UP)));\
        //ACTION RIGHT
        if (pushbutton0_state() == 1){
            if (!simon_doesnt_say) {
                testArrActions.ACTION_RIGHT = true;
                printf("test arr RIGHT LEFT and simon didnt didnt say ! \n");
            }
            printf("test arr RIGHT LEFT but simon didnt say \n");
            //printf("button UP reading %lu \n ", (unsigned long)(nrf_gpio_pin_read(BUTTON_UP)));
            printf("button 0 \n");
            buttonRead = true;
            buttonThing.button0 = true;
        }
        else if (pushbutton1_state() == 1){
            if (!simon_doesnt_say) testArrActions.ACTION_UP = true;
            //printf("button UP reading %lu \n ", (unsigned long)(nrf_gpio_pin_read(BUTTON_UP)));
            printf("button 1 \n");
            buttonRead = true;
            buttonThing.button1 = true;
        }
        else if (pushbutton2_state() == 1){
            if (!simon_doesnt_say) testArrActions.ACTION_JUMPING_JACK = true;
            //printf("button UP reading %lu \n ", (unsigned long)(nrf_gpio_pin_read(BUTTON_UP)));
            printf("button 2 \n");
            buttonRead = true;
            buttonThing.button2 = true;
        }
        else if (pushbutton3_state() == 1){
            if (!simon_doesnt_say) testArrActions.ACTION_JAZZ_HANDS = true;
            //printf("button UP reading %lu \n ", (unsigned long)(nrf_gpio_pin_read(BUTTON_UP)));
            printf("button 3 \n");
            buttonRead = true;
            buttonThing.button3 = true;
        }
        else if (pushbutton4_state() == 1){
            if (!simon_doesnt_say) testArrActions.ACTION_PUNCH = true;
            //printf("button UP reading %lu \n ", (unsigned long)(nrf_gpio_pin_read(BUTTON_UP)));
            printf("button 4 \n");
            buttonRead = true;
            buttonThing.button4 = true;
        }

        nrf_delay_ms(10);     //ENSURE WHOEVERS DOING IT PRESSES BUTTON DOWN FOR MORE THAN 10 ms
    }
    if (!buttonRead){
        //simon got lazy and didnt press a button, even tho he did Simon Says big button at first!
        //sets default action none to true
        game_actions_t noneActions = {.ACTION_NONE = true, .ACTION_UP = false, .ACTION_RIGHT = false, .ACTION_JUMPING_JACK = false, .ACTION_JAZZ_HANDS = false,
    .ACTION_PUNCH = false};
        return noneActions;
    }
    if (testArrActions.ACTION_NONE == true){
        printf("UH OH NONE IS TRUE \n");
    }
    if (testArrActions.ACTION_RIGHT == true){
        printf("UH OH RIGHT IS TRUE \n");
    }
    return testArrActions;
}

bool simonSays(){   //READS SIMON BUTTON: used for while; if Simon says, we need to send the radio
    return simon_says;
}

bool simonDoesntSay(){   //READS SIMON BUTTON: used for while; if Simon says, we need to send the radio
    return simon_doesnt_say;
}

bool setSimonSays(bool set){
    simon_says = set;
    return set;
}

bool setSimonDoesnt(bool set){
    simon_doesnt_say = set;
    return set;
}

bools_buttons getButtonReadings(){
    return buttonThing;
}

bool getMode(){
    return mode;
}

bool setMode(bool set){
    mode = set;
    return mode;
}

void resetButtonReadings(){
    buttonThing = (bools_buttons){.button0 = false, .button1 = false,
                              .button2 = false, .button3 = false,
                              .button4 = false};
}

uint8_t grab_arr_actions(){
    //FLASH GREEN LED: START PRESSING ON CONTROLLER SIMON
    game_actions_t arrRead = read_buttons();
    // const bool flags[7] = {arrRead.ACTION_NONE, arrRead.ACTION_UP, arrRead.ACTION_JUMPING_JACK, arrRead.ACTION_JAZZ_HANDS};

    uint8_t actionsInt = 0;
    //SET A BIT FOR MODE: THIS IS THE VERY LAST BIT IN IT --> auto set to 0, only 1 if mode is 1
    if (mode == true){
            printf("IN ACTION NONE \n");
            actionsInt |= 0b00000001;
    }
    
    if (arrRead.ACTION_NONE == true){
        printf("IN ACTION NONE \n");
        actionsInt |= 0b10000000;
    }
    else if (arrRead.ACTION_UP == true){
        actionsInt |= 0b01000000;
    }
    else if (arrRead.ACTION_JUMPING_JACK == true){
        actionsInt |= 0b00001000;
    }
    else if (arrRead.ACTION_JAZZ_HANDS == true){
        actionsInt |= 0b00000100;
    }
    else if (arrRead.ACTION_RIGHT){
        actionsInt |= 0b00100000;    // needa shift >> 5
    }
    else if (arrRead.ACTION_PUNCH){
        actionsInt |= 0b00010000;    // needa shift >> 4
    }

    // for (int i = 0; i <= 6; i++){
    //     if (flags[i]) {
    //         actionsInt |= (1U << (7 - i));   //put 1 in the right spot
    //     }
    // }
    printf("ACTIONS INT ABT TO BE SENT: %u \n", actionsInt);
    return actionsInt;



    }



