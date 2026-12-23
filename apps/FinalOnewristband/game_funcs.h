
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "lsm6dso.h"

#define DEVICE_ID 0x17
#define PROJECT_ID 0x43


typedef struct {
  bool ACTION_NONE;
  bool ACTION_UP;
  bool ACTION_RIGHT;
  bool ACTION_JUMPING_JACK;
  bool ACTION_JAZZ_HANDS;
  bool ACTION_PUNCH;
} game_actions_t;

uint8_t  action_judge(uint8_t received);
void start_game_imu(void);
void game_step(void);
uint8_t read_from_central();

//only used for two player
uint8_t read_from_player_1(void);