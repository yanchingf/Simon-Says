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

#include "game_funcs.h"
#include "radio.h"
#include "nrf_gpio.h"

// Global variables



NRF_TWI_MNGR_DEF(twi_mngr_instance, 1, 1);
APP_TIMER_DEF(my_timer);

//game_actions_t actions = {true, false, false, false, false, false, false};
static uint8_t score_count_player_one = 0;
static uint8_t score_count_player_two = 0;

//State for radio:
uint8_t waiting = 1;

bool two_player_mode;


int main(void) {
    printf("Board started!\n");
    radio_init();

    nrf_drv_twi_config_t i2c_config = NRF_DRV_TWI_DEFAULT_CONFIG;
    i2c_config.scl = I2C_QWIIC_SCL;
    i2c_config.sda = I2C_QWIIC_SDA;
    i2c_config.frequency = NRF_DRV_TWI_FREQ_100K;

    ret_code_t err = nrf_twi_mngr_init(
        &twi_mngr_instance, &i2c_config
    );

    printf("TWI init result: %lu\n", (unsigned long)err);

    lsm6dsoagr_init(&twi_mngr_instance);

    printf("PLAYER DEVICE ID: 0x%02X\n", DEVICE_ID);
    
        while(1){
            printf("HELLO");
            uint8_t received = -1;
            //STATE: waiting for actions sent
            received = read_from_central();
            printf("received: %d", received);
            two_player_mode = received & 0x01;
            
            //STATE: Judge action
            if (received == 3){
                printf("BIGG ERROR STOP \n");
            }
            else {
                //send right away if youre 16 (player 1)
                if (DEVICE_ID == 0x16){
                    uint8_t result = action_judge(received);
                    printf("result %d \n ", result);
                    received = -1;

                    //STATE: Sending results back
                    uint8_t payloadStuffedActions[5] = {0x43, 0x43, 0x43, 0x15, result};    //ptr to output of the grab_arr_actions()
                    radio_send(payloadStuffedActions, 5);
                    printf("sent");
                }
                else if (DEVICE_ID == 0x17){
                    uint8_t result = action_judge(received);
                    printf("result %d \n ", result);
                    received = -1;
                    //check for 16's packet, and if he sent u his id to 0x17 ur good to send
                    
                    uint8_t player1Sent = read_from_player_1();
                    if (player1Sent == 3){
                        printf("BIG ERROR: PLAYER 2 DIDNT GET GOOD TO GO SIGNAL FROM PLAYER 1 \n");
                    }
                    else if (player1Sent == 0x16){

                        //STATE: Sending results back
                        uint8_t payloadStuffedActions[5] = {0x43, 0x43, 0x43, 0x15, result};    //ptr to output of the grab_arr_actions()
                        radio_send(payloadStuffedActions, 5);
                        printf("sent");
                    }
                }

                // CHECK IF THE MODE IS TWO PLAYER (look at last bit of received)!!! IF it is,
                // and if I am the FIRST player (MY device ID is 16), then I will send PLAYER 2 a 17, a GO to send HIS 
                // results back to central
                //uint8_t checkMode = 0;
                if (two_player_mode == true){
                    if (DEVICE_ID == 0x16){
                        // note 0x10 is the message for GO to send for device id 0x17
                        nrf_delay_ms(500);   //allow player 2 to def be done reading
                        uint8_t payloadStuffedActions[5] = {0x43, 0x43, 0x43, 0x17, 0x16};
                        radio_send(payloadStuffedActions, 5);
                        printf("sent");
                    }
                }
                //loop back to waiting state
            }
        }
    }
