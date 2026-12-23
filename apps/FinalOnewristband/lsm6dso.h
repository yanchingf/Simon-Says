// LSM6DSO accelerometer and magnetometer

#pragma once

#include "nrf_twi_mngr.h"

// Chip addresses for accelerometer and magnetometer
static const uint8_t LSM6DSOAGR_ADDR = 0b1101010;
static const uint8_t LSM6DSOAGR_ADDR_HIGH = 0b1101011;
//static const uint8_t LSM6DSOAGR_ADDR_HIGH = 0b1101010;
const uint16_t* get_raw_accel_data();
// Measurement data type
typedef struct {
  float x_axis;
  float y_axis;
  float z_axis;
} lsm6dsoagr_measurement_t;

typedef enum {
  OUTX_L_G = 0x22,
  OUTX_H_G = 0x23,
  OUTY_L_G = 0x24,
  OUTY_H_G = 0x25,
  OUTZ_L_G = 0x26,
  OUTZ_H_G = 0x27,
  
  OUT_X_L_A = 0x28,
  OUT_X_H_A = 0x29,
  OUT_Y_L_A = 0x2A,
  OUT_Y_H_A = 0x2B,
  OUT_Z_L_A = 0x2C,
  OUT_Z_H_A = 0x2D,

  CTRL2_G = 0x11,
  CTRL1_XL = 0x10,
  CTRL3_C = 0x12,

  WHO_AM_I = 0x0F   //0b01101100   --> 108

}lsm6dso_reg_t; 

// Function prototypes

// Initialize and configure the LSM303AGR accelerometer/magnetometer
//
// i2c - pointer to already initialized and enabled twim instance
void lsm6dsoagr_init(const nrf_twi_mngr_t* i2c);

lsm6dsoagr_measurement_t lsm6dsoagr_read_accelerometer();
lsm6dsoagr_measurement_t lsm6dsoagr_read_gyro();

// Read all three axes on the accelerometer
//
// 
// lsm6dsoagr_measurement_t lsm303agr_read_accelerometer(void);

// // Read all three axes on the gyroscope
// //
// // 
// lsm6dsoagr_measurement_t lsm303agr_read_gyroscope(void);

