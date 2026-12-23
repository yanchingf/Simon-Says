
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "lsm6dso.h"

typedef struct {
  bool ACTION_NONE;
  bool ACTION_UP;
  bool ACTION_DOWN;
  bool ACTION_RIGHT;
  bool ACTION_LEFT;
  bool ACTION_JUMPING_JACK;
  bool ACTION_JAZZ_HANDS;
} game_actions_t;

uint8_t  action_judge(lsm6dsoagr_measurement_t acc1, lsm6dsoagr_measurement_t gy1, game_actions_t actions);
void start_game_imu(void);
void game_step(void);
void read_from_central(void);