
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>

#include "nrf_delay.h"
#include "nrf_twi_mngr.h"

#include "microbit_v2.h"
#include "app_timer.h"
#include <time.h>
#include "control.h"
#include "radio.h"
#include "buttons.h"
#include "tft.h"




// #include "button.h"

// Global variables
NRF_TWI_MNGR_DEF(twi_mngr_instance, 1, 1);
APP_TIMER_DEF(my_timer);

// game_actions_t actions = {true, false, false, false, false, false, false};
static float scoreCount = 0;
static float scoreCount2 = 0;

uint8_t countSimonSaid = 0;

//STATE
uint8_t started = 0;

//bool mode = 0;   //one or two player



int main(void) {
  printf("Board started!\n");
  radio_init();
  //time frame: allow 5 seconds for Simon to press buttons, then 
  //5 seconds of readings (100 iterations)
  //game state loop (outer) needs to keep running
  //finite state machine --> started goes to started but when button press
  //then we go to another state of how flow of how game flows

//STATE: Game Started (reflash to restart for new players)

//   while (1) {

//       pushbutton0_state();
//       pushbutton1_state();
//       pushbutton2_state();
//       pushbutton3_state();
//       pushbutton4_state();
//       pushbutton5_state();
//       pushbutton6_state();

//       printf("\n");

//       nrf_delay_ms(2000);
//   }



  tft_init();
  pushbuttons_init();
  // White background, big black text, centered
while(1){
  tft_fill_screen(TFT_WHITE);
  // scale 6 = 36 px per character: "Simon" is 180 px wide, "Says" is 144 px
  tft_draw_string(30, 110, "Simon", TFT_BLACK, TFT_WHITE, 6);
  tft_draw_string(48, 164, "Says", TFT_BLACK, TFT_WHITE, 6);

  tft_draw_string(50, 230, "Red: 2-Player", TFT_BLACK, TFT_WHITE, 2);
  tft_draw_string(50, 252, "Blue 1-Player", TFT_BLACK, TFT_WHITE, 2);

  while (!simonSays() && !simonDoesntSay()){
    poll_simon_says();
    nrf_delay_us(1000);    //hold off till Simon Says
    //mode:
    if (simonSays()){
      setMode(true);
    }
    if (simonDoesntSay()){
      setMode(false);
    }
    started = 1;
  }
    //MODE:
    setSimonSays(false);
    setSimonDoesnt(false);
    tft_fill_screen(TFT_WHITE);
    tft_draw_string(30, 110, "Starting ...", TFT_BLACK, TFT_WHITE, 6);
    nrf_delay_ms(5000);
    tft_fill_screen(TFT_WHITE);


  while (countSimonSaid < 10){
    //can add simonDoesntSay() red button
    //STATE: sending over new ACTION
    //uint8_t ans = nrf_gpio_pin_read(BUTTON_SIMON_SAYS);
    //printf("ans is %i \n", ans);
    while (!simonSays() && !simonDoesntSay()){
        poll_simon_says();
        nrf_delay_us(1000);    //hold off till Simon Says
    }

    countSimonSaid++;
    printf("before arr grabbed \n");
    uint8_t actionsArrSend = grab_arr_actions();
    
    bools_buttons whatsButtonPressRn = getButtonReadings();
    // print out button reading on the screen
    if (whatsButtonPressRn.button0){
        
      tft_draw_string(30, 110, "RIGHT/LEFT", TFT_BLACK, TFT_WHITE, 6);
    }
    else if (whatsButtonPressRn.button1){
      
      tft_draw_string(30, 110, "UP/DOWN", TFT_BLACK, TFT_WHITE, 6);
    }
    else if (whatsButtonPressRn.button2){
      tft_draw_string(30, 110, "JUMPING JACK!!", TFT_BLACK, TFT_WHITE, 6);
    }
    else if (whatsButtonPressRn.button3){
      tft_draw_string(30, 110, "** JAZZ HANDS **", TFT_BLACK, TFT_WHITE, 6);
    }
    else if (whatsButtonPressRn.button4){
      tft_draw_string(30, 110, "PUNCH!", TFT_BLACK, TFT_WHITE, 6);
    }
    uint8_t oldPacket[127];

    while (packet_available()){
        get_packet(oldPacket);
    }
    printf("after arr grabbed \n");
    uint8_t payloadStuffedActions[5] = {0x43, 0x43, 0x43, 0x16, actionsArrSend};    //ptr to output of the grab_arr_actions()
    //printf("%i\n", payloadStuffedActions[1]);
    radio_send(payloadStuffedActions, 5);

    if (getMode() == true){
      // ALSO SEND OVER THE ACTION INFO TO PLAYER 2's device id, if its two player!!

      nrf_delay_ms(50);
      uint8_t payloadStuffedActions[5] = {0x43, 0x43, 0x43, 0x17, actionsArrSend};    //ptr to output of the grab_arr_actions()
      //printf("%i\n", payloadStuffedActions[5]);
      radio_send(payloadStuffedActions, 5);
    }

    setSimonSays(false);
    setSimonDoesnt(false);

    //STATE: WAITing for response
    if (getMode() == false){
      printf("IN NOT MODE PLAYER 2 \n");
      uint8_t result = read_from_wristband();
      if (result == 3){
        tft_fill_screen(TFT_WHITE);
        tft_draw_string(30, 110, "Packet Lost ... Whoops!", TFT_BLACK, TFT_WHITE, 3);
        nrf_delay_ms(1000);

      }
      else if (result == 0){
        tft_fill_screen(TFT_GREEN);
        tft_draw_string(30, 110, "SUCCESS!", TFT_BLACK, TFT_GREEN, 6);
        scoreCount = scoreCount + 1;
        nrf_delay_ms(1000);

      }
      else if (result == 1){
        tft_fill_screen(TFT_ORANGE);
        tft_draw_string(30, 110, "Almost ...", TFT_WHITE, TFT_ORANGE, 6);
        scoreCount = scoreCount + 0.5;
        nrf_delay_ms(1000);

      }
      else{
        tft_fill_screen(TFT_RED);
        tft_draw_string(30, 110, "FAIL!", TFT_BLACK, TFT_RED, 6);
        scoreCount = scoreCount;
        nrf_delay_ms(1000);

      }
      tft_fill_screen(TFT_WHITE);
      resetButtonReadings();
    }


    //TWO PLAYER MODE
    if (getMode() == true){
      printf("IN MODE PLAYER 2 \n");
      two_player result = read_from_wristband_two_player();
      printf("P1 result: %d\n", result.return1);
      printf("P2 result: %d\n", result.return2);

      //ERROR CHECK
      if (result.return1 == 3 || result.return2 == 3){
        printf("%i", result.return1);
        printf("%i", result.return2);
        tft_fill_screen(TFT_WHITE);
        tft_draw_string(30, 110, "Packet Lost ... Whoops!", TFT_BLACK, TFT_WHITE, 3);
        nrf_delay_ms(1000);
      }
      else{
        printf("GOT PAST NO PACKETS FROM EITHER ONE");
      // SHOW PlAYER 1 RESULT
        if (result.return1 == 0){
          tft_fill_screen(TFT_GREEN);
          tft_draw_string(30, 110, "PLAYER 1: SUCCESS!", TFT_BLACK, TFT_GREEN, 6);
          scoreCount = scoreCount + 1;
          nrf_delay_ms(1000);
        }
        else if (result.return1 == 1){
          tft_fill_screen(TFT_ORANGE);
          tft_draw_string(30, 110, "PLAYER 1: Almost ...", TFT_WHITE, TFT_ORANGE, 6);
          scoreCount = scoreCount + 0.5;
          nrf_delay_ms(1000);

        }
        else{
          tft_fill_screen(TFT_RED);
          tft_draw_string(30, 110, "PLAYER 1: FAIL!", TFT_BLACK, TFT_RED, 6);
          scoreCount = scoreCount;
          nrf_delay_ms(1000);

        }
        // SHOW RESULT FOR PLAYER 2
        if (result.return2 == 0){
          tft_fill_screen(TFT_GREEN);
          tft_draw_string(30, 110, "PLAYER 2: SUCCESS!", TFT_BLACK, TFT_GREEN, 6);
          scoreCount2 = scoreCount2 + 1;
          nrf_delay_ms(1000);
        }
        else if (result.return2 == 1){
          tft_fill_screen(TFT_ORANGE);
          tft_draw_string(30, 110, "PLAYER 2: Almost ...", TFT_WHITE, TFT_ORANGE, 6);
          scoreCount2 = scoreCount2 + 0.5;
          nrf_delay_ms(1000);

        }
        else{
          tft_fill_screen(TFT_RED);
          tft_draw_string(30, 110, "PLAYER 2: FAIL!", TFT_BLACK, TFT_RED, 6);
          scoreCount2 = scoreCount2;
          nrf_delay_ms(1000);

        }
      //resetButtonReadings();
    }
    tft_fill_screen(TFT_WHITE);
    resetButtonReadings();
    }

  }

    tft_fill_screen(TFT_WHITE);

    tft_draw_string(30, 50, "Game", TFT_BLACK, TFT_WHITE, 6);
    tft_draw_string(48, 104, "Over", TFT_BLACK, TFT_WHITE, 6);

    //NOTE: IN NEXT 8 LINES OF CODE, USED AI FOR FORMATTING HOW TO OUTPUT SCORE AS CHAR HERE
    char score1[30];
    char score2[30];

    sprintf(score1, "P1 Score: %.1f", scoreCount);
    tft_draw_string(30, 190, score1, TFT_BLACK, TFT_WHITE, 2);

    if (getMode()) {
      sprintf(score2, "P2 Score: %.1f", scoreCount2);
      tft_draw_string(30, 210, score2, TFT_BLACK, TFT_WHITE, 2);
    }
    // AI PART STOPS

    //give them a sec to read score
    nrf_delay_ms(4000);

    countSimonSaid = 0;
    scoreCount = 0;
    scoreCount2 = 0;


    nrf_delay_ms(5000);


    //STATE: GAME ENDED
}
}


