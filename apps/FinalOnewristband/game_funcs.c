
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


static game_actions_t current_actions = { };

APP_TIMER_DEF(my_timer);

volatile bool read_sensor_flag = false;


//we'll need a get_device_id() and update_device_score()

// Read sensor when callback 
static void print_acc(void* _unused) {
  read_sensor_flag = true;
}


uint8_t read_from_central(void) {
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
        if (receivedPkt[24] == 0x43 && receivedPkt[25] == 0x43 && receivedPkt[26] == 0x43 && receivedPkt[27] == DEVICE_ID && receivedPkt[28] != 0x16){
            received = receivedPkt[28];
            myPacket = true;   //GOT MY PACKET!! STOP WHILE 
            return received;
        }
    }
    nrf_delay_ms(1);    //hold off till we get Simon's packet
    count++;
  }
  printf("OUT! \n");

  return 3;
}


// ony used for player 2
uint8_t read_from_player_1(void) {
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
        if (receivedPkt[24] == 0x43 && receivedPkt[25] == 0x43 && receivedPkt[26] == 0x43 && receivedPkt[27] == 0x17 && receivedPkt[28] == 0x16){  //note here its player_1 ID
            received = receivedPkt[28];
            myPacket = true;   //GOT packet from player 1; I am good to go to send back to central microcontroller!
            return received;
        }
    }
    nrf_delay_ms(1);    //hold off till we get Simon's packet
    count++;
  }
  printf("OUT! \n");

  return 3;
}


// Judge for each wristband
uint8_t action_judge(uint8_t received){
  current_actions = (game_actions_t){0};
  printf("IN ACTION JUDGE \n");
  if (received >> 7 == 1){
    printf("uh oh \n");
    current_actions.ACTION_NONE = true;     //the person wins something
  }
  //populate current_actions array
  else if (received >> 6 == 1){
    printf("got here");
    current_actions.ACTION_UP = true;
    printf("UP/DOWN! \n");
  }
  else if (received >> 5 == 1){
    current_actions.ACTION_RIGHT = true;
  }
  else if (received >> 4 == 1){
    current_actions.ACTION_PUNCH = true;
  }
  else if (received >> 3 == 1){
    current_actions.ACTION_JUMPING_JACK = true;
    printf("JUMPING JACK! \n");
  }
  else if (received >> 2 == 1){
    current_actions.ACTION_JAZZ_HANDS = true;
    printf("JAZZ! \n");
  }
  // else if (received >> 2 == 1){
  //   current_actions.ACTION_JAZZ_HANDS = true;
  // }
  printf("Here! \n");

  bool success = false;
  bool almost = false;
  printf("GO! \n");
  // FLASH A FAT GREEN LED SO PLAYERS KNOW THAT READINGS HAVE STARTED!!!!
  float arr[100][6] = {};
  //grab 100 measurements
  for (int i = 0; i < 100; i++){
    lsm6dsoagr_measurement_t acc  = lsm6dsoagr_read_accelerometer();
    lsm6dsoagr_measurement_t gyro = lsm6dsoagr_read_gyro();
    printf("acc x: %f \n", acc.x_axis);
    printf("acc y: %f \n", acc.y_axis);
    printf("acc z: %f \n", acc.z_axis);
    
    printf("gyro x: %f \n", gyro.x_axis);
    printf("gyro y: %f \n", gyro.y_axis);
    printf("gyro z: %f \n", gyro.z_axis);
    arr[i][0] = acc.x_axis;
    arr[i][1] = acc.y_axis;
    arr[i][2] = acc.z_axis;
    arr[i][3] = gyro.x_axis;
    arr[i][4] = gyro.y_axis;
    arr[i][5] = gyro.z_axis;

    nrf_delay_ms(10);
  }
  printf("STOP! \n");

  // WORKING: 0b1000000
  if (current_actions.ACTION_NONE){      //IE SIMON DID NOT SAY! (button not pressed)
    //NOTE: tricky cuz even if u move slightly at any point during measurement period, success is set to false and u move on
    printf("IN ACTION NONE \n");
    for (int i = 0; i < 100; i++){
      if (arr[i][0] > 0.6 || arr[i][1] > 0.6 || arr[i][2] > 1.3 || arr[i][3] > 15  || arr[i][4] > 15 || arr[i][5] > 15){
        success = false;       //FLOPPED: YOU MOVED!!
        almost = false;
        break;
        //printf("SUCCESS!");
      }
      // else if {
      //   almost = true;       //YELLOW LED FLASHES
      //   //printf("ALMOST!");
      // }
      //note: initialized to false so no need to set success and almost to false
      else{
        almost = false;
        success = true;  //Didn't do much :)
      }
    }
    if (success){
      printf("SUCCESS!");
    }
    else if (almost){
      printf("ALMOST!");
    }
    else{
      printf("FLOP! :(");
    }
    printf("1!");
  }
  
  // WORKING: 0b01000000-- basically up/down here
  else if (current_actions.ACTION_UP){
    printf("IN ACTION UP :) \n");
    for (int i = 0; i < 100; i++){
      if (arr[i][2] > 3){     //going up well
        success = true;       //GREEN LED FLASHES
        break;
        //printf("SUCCESS!");
      }
      else if (arr[i][2] < -3){   //going down well
        success = true;       //YELLOW LED FLASHES
        //printf("ALMOST!");
      }
      else if (arr[i][2] > 2){
        almost = true;       //YELLOW LED FLASHES
        //printf("ALMOST!");
      }
      else if (arr[i][2] < -2){
        almost = true;       //YELLOW LED FLASHES
        //printf("ALMOST!");
      }
      //note: initialized to false so no need to set success and almost to false
    }
    if (success){
    printf("SUCCESS!");
    }
    else if (almost){
      printf("ALMOST!");
    }
    else{
      printf("FLOP! :(");
    }
    // printf("1-kou!");
  }


  // 0b00100000
  else if (current_actions.ACTION_RIGHT){
    printf("IN ACTION RIGHT \n");
    for (int i = 0; i < 100; i++){
      if (arr[i][1] > 1.5){     //going right well
        success = true;       //GREEN LED FLASHES
        break;
      }
      else if (arr[i][1] < -1.5){   //going left well
        success = true;       
      }
      else if (arr[i][1] > 0.85){
        almost = true;       
      }
      else if (arr[i][1] < -0.85){
        almost = true;       
      }
    }
    if (success){
      printf("SUCCESS!");
    }
    else if (almost){
      printf("ALMOST!");
    }
    else{
      printf("FLOP! :(");
    }
  }

  //WORKING: 0b00001000
  else if (current_actions.ACTION_JUMPING_JACK){   //0b00001000
    printf("in jumping jack \n");
    for (int i = 0; i < 100; i++){
      //gyro moves enough in z gyro
      if ((arr[i][5] < -40 || arr[i][5] > 40) && arr[i][2] > 1.5){    //hands moving outward and up at same time
        success = true;       //GREEN LED FLASHES
        break;
        //printf("SUCCESS!");
      }
      //gyro moves enough in z gyro
      else if ((arr[i][5] < -30 || arr[i][5] > 30)){
        almost = true;       //YELLOW LED FLASHES
        //printf("ALMOST!");
      }
      else if (arr[i][2] > 1.5){
        almost = true;
      }
      //note: initialized to false so no need to set success and almost to false
    }
    if (success){
      printf("SUCCESS!");
    }
    else if (almost){
      printf("ALMOST!");
    }
    else{
      printf("FLOP! :(");
    }
  }

  // WORKING: 0b0000100
  else if (current_actions.ACTION_JAZZ_HANDS){
    printf("in jazz hands \n");
    for (int i = 0; i < 100; i++){
      if (arr[i][3] > 200 || arr[i][3] < -200 || arr[i][4] > 200 || arr[i][4] < -200 || arr[i][5] < -200 || arr[i][5] > 200){
        success = true; //GREEN LED FLASHES
        break;
        //printf("SUCCESS!");
      }
      else if (arr[i][3] > 100 || arr[i][3] < -100 || arr[i][4] > 100 || arr[i][4] < -100 || arr[i][5] < -100 || arr[i][5] > 100){
        almost = true;       //YELLOW LED FLASHES
        //printf("ALMOST!");
      }
      //note: initialized to false so no need to set success and almost to false
    }
    if (success){
      printf("SUCCESS!");
      return 0;
    }
    else if (almost){
      printf("ALMOST!");
      return 1;
    }
    else{
      printf("FLOP! :(");
      return 2;
    }
  }

    // 0b00010000
  else if (current_actions.ACTION_PUNCH){
    printf("in PUNCH \n");
    //pretty clear cut action; x-dir is negative in outward from player's body direction
    for (int i = 0; i < 100; i++){
      if (arr[i][0] > 2.5){
        success = true; 
        break;
      }
      else if (arr[i][0] > 1.5){
        almost = true;       
      }
      //note: initialized to false so no need to set success and almost to false
    }
    if (success){
      printf("SUCCESS!");
      return 0;
    }
    else if (almost){
      printf("ALMOST!");
      return 1;
    }
    else{
      printf("FLOP! :(");
      return 2;
    }
  }

  //reset our current_actions until next "Simon says"
  //note dont need this; the grab arr funct and read buttons initializes all to false at each "Simon" press
  //current_actions = {.ACTION_NONE = false, .ACTION_UP = false, .ACTION_RIGHT = false, .ACTION_JUMPING_JACK = false, .ACTION_JAZZ_HANDS = false,
  //.ACTION_PUNCH = false};

  if (success){
    printf("two!");
    return 0;
  }
  else if (almost){
    return 1;
  }
  else{
    return 2;
  }

}

