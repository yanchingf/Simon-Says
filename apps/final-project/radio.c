// Radio 15.4 send for the game
//
// Sends wireless packets via the 802.15.4 radio

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "nrf.h"
#include "nrf_delay.h"
#include "nrf_gpio.h"

// Pin configurations
#include "microbit_v2.h"

#include "nrf_802154.h"

#include "radio.h"

#define PSDU_MAX_SIZE (127) // Max length of a packet
#define FCS_LENGTH (2) // Length of the Frame Control Sequence

static volatile bool packet_received = false;
static volatile uint8_t received_actions = 0;
static volatile uint8_t expected_device_id = 0;

// Addresses (source and destination)
static uint8_t src_pan_id[] = {0xcd, 0xab};
static uint8_t src_extended_addr[] = {0xdc, 0xa9, 0x35, 0x7b, 0x73, 0x36, 0xce, 0xf4};
static uint8_t dst_extended_addr[] = {0x50, 0xbe, 0xca, 0xc3, 0x3c, 0x36, 0xce, 0xf4};

// TX Packet (static: the transmit is async, so the buffer must outlive the call)
static uint8_t pkt[PSDU_MAX_SIZE];
static uint8_t seq_num = 0;

// callback fn when tx starts
void nrf_802154_tx_started(const uint8_t* p_frame) {
	printf("tx started\n");
}

// callback fn when tx fails
void nrf_802154_transmit_failed(const uint8_t* p_frame, nrf_802154_tx_error_t error) {
	printf("tx failed error %u!\n", error);
}

// callback fn for successful tx
void nrf_802154_transmitted_raw(const uint8_t* p_frame, uint8_t* p_ack, int8_t power, uint8_t lqi) {
	printf("frame was transmitted!\n");
}

void radio_init(void) {
  // Configure 154 radio
  printf("About to init\n");
  nrf_802154_init();
  printf("Done with init\n");
  nrf_802154_channel_set(11);
  nrf_802154_auto_ack_set(false);
  nrf_802154_promiscuous_set(true);
  nrf_802154_pan_id_set(src_pan_id);
  printf("Radio configured!\n");

  nrf_802154_extended_address_set(src_extended_addr);

  // Fixed part of the packet (length, seq, and result are filled in per send)
  pkt[1] = 0x01; /* Frame Control Field */
  pkt[2] = 0xcc; /* Frame Control Field */
  pkt[4] = 0xff; /* Destination PAN ID 0xffff */
  pkt[5] = 0xff; /* Destination PAN ID */
  memcpy(&pkt[6], dst_extended_addr, 8); /* Destination extended address */
  memcpy(&pkt[14], src_pan_id, 2); /* Source PAN ID */
  memcpy(&pkt[16], src_extended_addr, 8);/* Source extended address */
  pkt[24] = 0xAB; /* Payload */
  pkt[25] = 0xBA; /* */
  pkt[26] = 0xCC; /* */
}

void radio_send_result(uint8_t device_id, uint8_t outcome) {
  pkt[0] = 28 + FCS_LENGTH; /* Length for nrf_transmit (length of pkt + FCS) */
  pkt[3] = seq_num++; /* Sequence number */
  pkt[27] = device_id; /* Device ID */
  pkt[28] = outcome; /* 0 = success, 1 = almost, 2 = flop */

  // Send packet
  if (!nrf_802154_transmit_raw(pkt, true)) {
    printf("Failure to send radio packet!\n");
  } else {
    printf("Sent successfully!\n");
  }
}

void nrf_802154_received_raw(uint8_t* p_data,
                            int8_t power,
                            uint8_t lqi) {

    printf("Packet: [ ");
    for (int i = 0; i <= p_data[0] - 2; i++) {
        printf("%02X ", p_data[i]);
    }
    printf("]\n");

    if (p_data[0] == 30 &&
        p_data[24] == 0xAB &&
        p_data[25] == 0xBA &&
        p_data[26] == 0xCC &&
        p_data[27] == expected_device_id) {

        received_actions = p_data[28];
        packet_received = true;
    }

    nrf_802154_buffer_free_raw(p_data);
}

void radio_start_receive(void) {
    if (nrf_802154_receive()) {
        printf("Entered receive mode\n");
    } else {
        printf("Could not enter receive mode\n");
    }
}

uint8_t radio_receive_actions(uint8_t device_id) {

    expected_device_id = device_id;
    packet_received = false;

    while (!nrf_802154_receive()) {
        nrf_delay_ms(1);
    }

    while (!packet_received) {
        // Wait for packet
    }

    return received_actions;
}

void radio_send_arr_actions(uint8_t device_id, uint8_t action_indices) {
  pkt[0] = 28 + FCS_LENGTH; /* Length for nrf_transmit (length of pkt + FCS) */
  pkt[3] = seq_num++; /* Sequence number */
  pkt[27] = device_id; /* Device ID */
  pkt[28] = action_indices; /* each bit corresponds to the action that we wanna send; note its all 0s if its none*/

  // Send packet
  if (!nrf_802154_transmit_raw(pkt, true)) {
    printf("Failure to send radio packet!\n");
  } else {
    printf("Sent successfully!\n");
  }
}
