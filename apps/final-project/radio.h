
#pragma once
#include <stdint.h>

void radio_init(void);
void radio_send_result(uint8_t device_id, uint8_t outcome);
void radio_start_receive(void);
void nrf_802154_received_raw(uint8_t* p_data, int8_t power, uint8_t lqi);
radio_send_arr_actions(uint8_t device_id, uint8_t action_indices);
uint8_t radio_receive_actions(uint8_t device_id);