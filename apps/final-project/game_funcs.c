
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

//grab unique Microbit identifier for this
#define DEVICE_ID 0x01 // or whatever it is so that we can tell l vs r vs central microbits
static game_actions_t current_actions = { .ACTION_NONE = true };

NRF_TWI_MNGR_DEF(twi_mngr_instance, 1, 1);
APP_TIMER_DEF(my_timer);

volatile bool read_sensor_flag = false;


//we'll need a get_device_id() and update_device_score()

// Read sensor when callback 
static void print_acc(void* _unused) {
  read_sensor_flag = true;
}

game_actions_t read_from_central(void) {
  radio_init();
  uint8_t received = radio_receive_actions(DEVICE_ID);

  game_actions_t actions = {
      .ACTION_NONE         = (received >> 7) & 1,
      .ACTION_UP           = (received >> 6) & 1,
      .ACTION_DOWN         = (received >> 5) & 1,
      .ACTION_RIGHT        = (received >> 4) & 1,
      .ACTION_LEFT         = (received >> 3) & 1,
      .ACTION_JUMPING_JACK = (received >> 2) & 1,
      .ACTION_JAZZ_HANDS   = (received >> 1) & 1
  };

  return actions;

}

// Judge for each wristband
uint8_t action_judge(game_actions_t actions){
      
      bool success = false;
      bool almost = false;
      printf("GO! \n");
      // FLASH A FAT GREEN LED SO PLAYERS KNOW THAT READINGS HAVE STARTED!!!!
      time_t start = time(NULL);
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
      printf("Time elapsed: %jd \n", time(NULL) - start);
      printf("STOP! \n");

      
      if (actions.ACTION_NONE){      //IE SIMON DID NOT SAY! (button not pressed)
        //NOTE: tricky cuz even if u move slightly at any point during measurement period, success is set to false and u move on
        
        for (int i = 0; i < 100; i++){
          if (arr[i][0] > 1 || arr[i][1] > 1 || arr[i][2] > 1.3 || arr[i][3] > 20  || arr[i][4] > 20 || arr[i][5] > 20){
            success = false;       //FLOPPED: YOU MOVED!!
            break;
            //printf("SUCCESS!");
          }
          else if (arr[i][0] > 0.6 || arr[i][1] > 0.6 || arr[i][2] > 1.15 || arr[i][3] > 15  || arr[i][4] > 15 || arr[i][5] > 15){
            almost = true;       //YELLOW LED FLASHES
            //printf("ALMOST!");
          }
          //note: initialized to false so no need to set success and almost to false
          else{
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
      }
      
      //UP ACTION
      if (actions.ACTION_UP){
        for (int i = 0; i < 100; i++){
          if (arr[i][2] > 1.5){
            success = true;       //GREEN LED FLASHES
            break;
            //printf("SUCCESS!");
          }
          else if (arr[i][2] > 1.0){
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
      }

      if (actions.ACTION_DOWN){
        for (int i = 0; i < 100; i++){
          if (arr[i][2] < -1.5){
            success = true;       //GREEN LED FLASHES
            break;
            //printf("SUCCESS!");
          }
          else if (arr[i][2] < -1.0){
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
      }

      if (actions.ACTION_RIGHT){
        for (int i = 0; i < 100; i++){
          if (arr[i][1] > 1.5){
            success = true;       //GREEN LED FLASHES
            break;
            //printf("SUCCESS!");
          }
          else if (arr[i][1] > 1.0){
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
      }

      if (actions.ACTION_LEFT){
        for (int i = 0; i < 100; i++){
          if (arr[i][1] < -1.5){
            success = true;       //GREEN LED FLASHES
            break;
            //printf("SUCCESS!");
          }
          else if (arr[i][1] < -1.0){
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
      }

      if (actions.ACTION_JUMPING_JACK){
        for (int i = 0; i < 100; i++){
          if ((arr[i][1] < -2 || arr[i][1] > 2) && arr[i][2] > 2.5){    //hands moving outward and up at same time
            success = true;       //GREEN LED FLASHES
            break;
            //printf("SUCCESS!");
          }
          else if ((arr[i][1] < -1.5 || arr[i][1] > 1.5) && arr[i][2] > 2.0){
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
      }

      if (actions.ACTION_JAZZ_HANDS){
        for (int i = 0; i < 100; i++){
          if (arr[i][3] > 100 || arr[i][4] > 100 || arr[i][5] > 100 || arr[i][3] < -100 || arr[i][4] < -100 || arr[i][5] < -100){
            success = true; //GREEN LED FLASHES
            break;
            //printf("SUCCESS!");
          }
          else if (arr[i][3] > 70 || arr[i][4] > 70 || arr[i][5] > 70 || arr[i][3] < -70 || arr[i][4] < -70 || arr[i][5] < -70){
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

      if (success){
        return 0;
      }
      else if (almost){
        return 1;
      }
      else{
        return 2;
      }

}

void start_game_imu(void) {

  // I2C
  nrf_drv_twi_config_t i2c_config = NRF_DRV_TWI_DEFAULT_CONFIG;
  i2c_config.scl = I2C_QWIIC_SCL;
  i2c_config.sda = I2C_QWIIC_SDA;
  ret_code_t err = nrf_twi_mngr_init(&twi_mngr_instance, &i2c_config);
  printf("TWI init result: %lu\n", (unsigned long)err);

  // IMU
  lsm6dsoagr_init(&twi_mngr_instance);

  // Radio
  //radio_init();
  game_actions_t game_current_actions = read_from_central();

  uint8_t result = action_judge(game_current_actions);
  //note: result is in LSB. so lemme put which wristband it is in MSB
  result |= DEVICE_ID << 5;
  
  radio_send_result(0x00, result);     //send it over to device 0 (central microcontroller)
}

