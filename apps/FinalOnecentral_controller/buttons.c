// Capacitive touch library
// Detects touch status of the logo touchpad

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "app_timer.h"
#include "nrf_delay.h"
#include "nrf_gpio.h"
#include "nrfx_gpiote.h"
#include "nrfx_timer.h"

#include "microbit_v2.h"

#include "buttons.h"


// PIN 0 is acc EDGE_P8
// PIN 5 is acc EDGE_P9
#define MICROBIT_PIN_P8 EDGE_P8     //fine     --> LITTLE YELLOW TOP (PIN 8)
#define MICROBIT_PIN_P1 EDGE_P1 //fine    --> LITTLE RED: MAP TO UP/DOWN
#define MICROBIT_PIN_P2 EDGE_P2 //fine     --> LITTLE YELLOW MID: MAP TO JUMPING JACK
#define MICROBIT_PIN_P3 EDGE_P3 //fine     --> LITTLE GREEN: MAP TO JAZZ HANDS
#define MICROBIT_PIN_P4 EDGE_P4 //fine      --> LITTLE YELLOW BOTTOM (PIN 4)
#define MICROBIT_PIN_P9 EDGE_P9       //fine    --> MAP TO SIMON_SAYS
#define MICROBIT_PIN_P6 EDGE_P6 //fine: BLUE    --> MAP TO SIMON_DOESNT_SAY


// https://www.adafruit.com/product/1439?srsltid=AYCX9vK8t9PIh5OR21hvcjcm0JNQZ0BId-sKSNmmTG5r2oEHuXaTlet5

// High-speed timer for timeout detection
static nrfx_timer_t TIMER4 = NRFX_TIMER_INSTANCE(0);

static bool button_state = false;
static bool last_reading = false;

APP_TIMER_DEF(my_timer);

// Status of the touch sensor
static bool touch_active = false;

static void disable_both_interrupts(){
  nrfx_gpiote_in_event_disable(TOUCH_LOGO);
  nrfx_timer_compare_int_disable(&TIMER4, NRF_TIMER_CC_CHANNEL1);
}

// Callback function for GPIO interrupts
static void gpio_handler(nrfx_gpiote_pin_t pin, nrf_gpiote_polarity_t action) {
  // Disable the GPIO interrupt event so you don't get multiple spurious events
  //nrfx_gpiote_in_event_disable(TOUCH_LOGO);

  disable_both_interrupts();

  // Implement me first!
  //printf("Not Touched Interrupt: %ld\n", nrfx_timer_capture(&TIMER4, NRF_TIMER_CC_CHANNEL0));
  touch_active = false;

}

void pushbuttons_init(void) {
    nrf_gpio_cfg_input(MICROBIT_PIN_P8, NRF_GPIO_PIN_PULLDOWN);
    nrf_gpio_cfg_input(MICROBIT_PIN_P1, NRF_GPIO_PIN_PULLDOWN);
    nrf_gpio_cfg_input(MICROBIT_PIN_P2, NRF_GPIO_PIN_PULLDOWN);
    nrf_gpio_cfg_input(MICROBIT_PIN_P3, NRF_GPIO_PIN_PULLDOWN);
    nrf_gpio_cfg_input(MICROBIT_PIN_P4, NRF_GPIO_PIN_PULLDOWN);
    nrf_gpio_cfg_input(MICROBIT_PIN_P9, NRF_GPIO_PIN_PULLDOWN);
    nrf_gpio_cfg_input(MICROBIT_PIN_P6, NRF_GPIO_PIN_PULLDOWN);
}

bool pushbutton0_state(void) {

    //printf("Button 0 state: %ld\n", nrf_gpio_pin_read(MICROBIT_PIN_P8));
    return nrf_gpio_pin_read(MICROBIT_PIN_P8);
}

bool pushbutton1_state(void) {

   // printf("Button 1 state: %ld\n", nrf_gpio_pin_read(MICROBIT_PIN_P1));
    return nrf_gpio_pin_read(MICROBIT_PIN_P1);
}

bool pushbutton2_state(void) {

   // printf("Button 2 state: %ld\n", nrf_gpio_pin_read(MICROBIT_PIN_P2));
    return nrf_gpio_pin_read(MICROBIT_PIN_P2);
}

bool pushbutton3_state(void) {

   // printf("Button 3 state: %ld\n", nrf_gpio_pin_read(MICROBIT_PIN_P3));
    return nrf_gpio_pin_read(MICROBIT_PIN_P3);
}

bool pushbutton4_state(void) {

   // printf("Button 4 state: %ld\n", nrf_gpio_pin_read(MICROBIT_PIN_P4));
    return nrf_gpio_pin_read(MICROBIT_PIN_P4);
}

bool pushbutton5_state(void) {

   // printf("Button 5 state: %ld\n", nrf_gpio_pin_read(MICROBIT_PIN_P9));
    return nrf_gpio_pin_read(MICROBIT_PIN_P9);
}

bool pushbutton6_state(void) {

   // printf("Button 6 state: %ld\n", nrf_gpio_pin_read(MICROBIT_PIN_P6));
    return nrf_gpio_pin_read(MICROBIT_PIN_P6);
}

static void timer_handler(nrf_timer_event_t event, void* context) {
  // Implement in a later step
  disable_both_interrupts();
  //printf("Touched Interrupt: %ld\n", nrfx_timer_capture(&TIMER4, NRF_TIMER_CC_CHANNEL0));
  touch_active = true;
}



// Helper function for starting a test
// A "capacitive test" consists of:
//  1. Driving the pad low
//  2. Changing to an input and allowing it to float high
//  3. Either triggering a GPIO interrupt when it becomes high or timing out
static void start_capacitive_test(void) {
  // set pin as output and clear it
  nrf_gpio_cfg(TOUCH_LOGO, NRF_GPIO_PIN_DIR_OUTPUT, NRF_GPIO_PIN_INPUT_DISCONNECT,
      NRF_GPIO_PIN_NOPULL, NRF_GPIO_PIN_S0S1, NRF_GPIO_PIN_NOSENSE);
  nrf_gpio_pin_clear(TOUCH_LOGO);

  // clear and resume timeout timer
  nrfx_timer_compare_int_enable(&TIMER4, NRF_TIMER_CC_CHANNEL1);
  nrfx_timer_clear(&TIMER4);
  nrfx_timer_resume(&TIMER4);

  

  // re-initialize and enable GPIO interrupt event
  nrfx_gpiote_in_config_t in_config = NRFX_GPIOTE_CONFIG_IN_SENSE_LOTOHI(true); // high-accuracy mode
  nrfx_gpiote_in_init(TOUCH_LOGO, &in_config, gpio_handler);
  nrfx_gpiote_in_event_enable(TOUCH_LOGO, true); // enable interrupts
}


static void repeated_callback(void* unused){
  start_capacitive_test();
}


// Starts continuously measuring capacitive touch for the logo
// Function returns immediately without blocking
void capacitive_touch_init(void) {
  // configure high-speed timer
  // timer should be 1 MHz and 32-bit
  nrfx_timer_config_t timer_config = {
    .frequency = NRF_TIMER_FREQ_1MHz,
    .mode = NRF_TIMER_MODE_TIMER,
    .bit_width = NRF_TIMER_BIT_WIDTH_32,
    .interrupt_priority = 4,
    .p_context = NULL
  };
  nrfx_timer_init(&TIMER4, &timer_config, timer_handler);

  // enable timeout
  nrfx_timer_compare(&TIMER4, NRF_TIMER_CC_CHANNEL1, 100, true);
  // enable, but pause the timer
  nrfx_timer_enable(&TIMER4);
  nrfx_timer_pause(&TIMER4);


  // new timer to repeat test
  app_timer_init();

  app_timer_create(&my_timer, APP_TIMER_MODE_REPEATED, repeated_callback);
  app_timer_start(my_timer, 500, NULL);

  // start the touch test
  //start_capacitive_test();
}

// Determines whether the logo is being touched
//	True means the logo is being touched
//	False means the logo is not being touched
//
// Function returns immediately without blocking
bool capacitive_touch_is_active(void) {
  // return latest reading from the capacitive touch sensor
  return touch_active;
}