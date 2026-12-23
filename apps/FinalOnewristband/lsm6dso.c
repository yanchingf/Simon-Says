// LSM6dso driver for Microbit_v2
//
// Initializes sensor and communicates over I2C
// Capable of reading temperature, acceleration, and magnetic field strength

#include <stdbool.h>
#include <stdint.h>

#include "lsm6dso.h"
#include "nrf_delay.h"

// Pointer to an initialized I2C instance to use for transactions
static const nrf_twi_mngr_t* i2c_manager = NULL;
static uint8_t imu_addr = 0x6A;

static uint16_t accel_readings[6];

// Helper function to perform a 1-byte I2C read of a given register
//
// i2c_addr - address of the device to read from
// reg_addr - address of the register within the device to read
//
// returns 8-bit read value
static uint8_t i2c_reg_read(uint8_t i2c_addr, uint8_t reg_addr) {
  uint8_t rx_buf = 0;
  nrf_twi_mngr_transfer_t const read_transfer[] = {
    //TODO: implement me
    NRF_TWI_MNGR_WRITE(i2c_addr, &reg_addr, 1, NRF_TWI_MNGR_NO_STOP),
   // NRF_TWI_MNGR_WRITE(i2c_addr, &reg_addr, 1, 0),
    NRF_TWI_MNGR_READ(i2c_addr, &rx_buf, 1, 0)
  };
  ret_code_t result = nrf_twi_mngr_perform(i2c_manager, NULL, read_transfer, 2, NULL);
  if (result != NRF_SUCCESS) {
    // Likely error codes:
    //  NRF_ERROR_INTERNAL            (0x0003) - something is wrong with the driver itself
    //  NRF_ERROR_INVALID_ADDR        (0x0010) - buffer passed was in Flash instead of RAM
    //  NRF_ERROR_BUSY                (0x0011) - driver was busy with another transfer still
    //  NRF_ERROR_DRV_TWI_ERR_OVERRUN (0x8200) - data was overwritten during the transaction
    //  NRF_ERROR_DRV_TWI_ERR_ANACK   (0x8201) - i2c device did not acknowledge its address
    //  NRF_ERROR_DRV_TWI_ERR_DNACK   (0x8202) - i2c device did not acknowledge a data byte
    printf("I2C transaction failed! Error: %lX\n", result);
  }

  return rx_buf;
}


// Helper function to perform a 1-byte I2C write of a given register
//
// i2c_addr - address of the device to write to
// reg_addr - address of the register within the device to write
static void i2c_reg_write(uint8_t i2c_addr, uint8_t reg_addr, uint8_t data) {

  uint8_t write_val[2] = {reg_addr, data};
  nrf_twi_mngr_transfer_t const write_transfer[] = {
    NRF_TWI_MNGR_WRITE(i2c_addr, write_val, 2, 0)
  };
  ret_code_t result = nrf_twi_mngr_perform(i2c_manager, NULL, write_transfer, 1, NULL);
  if (result != NRF_SUCCESS) {
    // Likely error codes:
    //  NRF_ERROR_INTERNAL            (0x0003) - something is wrong with the driver itself
    //  NRF_ERROR_INVALID_ADDR        (0x0010) - buffer passed was in Flash instead of RAM
    //  NRF_ERROR_BUSY                (0x0011) - driver was busy with another transfer still
    //  NRF_ERROR_DRV_TWI_ERR_OVERRUN (0x8200) - data was overwritten during the transaction
    //  NRF_ERROR_DRV_TWI_ERR_ANACK   (0x8201) - i2c device did not acknowledge its address
    //  NRF_ERROR_DRV_TWI_ERR_DNACK   (0x8202) - i2c device did not acknowledge a data byte
    printf("I2C transaction failed! Error: %lX\n", result);
  }

}



void lsm6dsoagr_init(const nrf_twi_mngr_t* i2c) {
    i2c_manager = i2c;
    nrf_delay_ms(500);

    // Disable I3C
    imu_addr = 0x6A;
    // i2c_reg_write(0x6A, 0x18, 0xE2);
    // nrf_delay_ms(500);

    // Check communication
    if (i2c_reg_read(imu_addr, WHO_AM_I) != 108){
      imu_addr = 0x6B;
    }
    uint8_t who = i2c_reg_read(imu_addr, WHO_AM_I);
    printf("IMU address: 0x%02X\n", imu_addr);
    printf("WHO AM I: %d\n", who);

    if(who!=108){
      printf("IMU NOT FOUND \n");
      while(1){
        nrf_delay_ms(1000);
      }
    }

    // Enable block data update and auto-increment
    i2c_reg_write(imu_addr, CTRL3_C, 0x44);
    i2c_reg_write(imu_addr, CTRL1_XL, 0x58);
    i2c_reg_write(imu_addr, CTRL2_G, 0x54);

    nrf_delay_ms(100);
}

void write_raw_accel_data(uint8_t x_l, uint8_t x_h, uint8_t y_l, uint8_t y_h, uint8_t z_l, uint8_t z_h){

  accel_readings[0] = x_l;
  accel_readings[1] = x_h;
  accel_readings[2] = y_l;
  accel_readings[3] = y_h;
  accel_readings[4] = z_l;
  accel_readings[5] = z_h;

}

const uint16_t* get_raw_accel_data(void){
  return accel_readings;
}

lsm6dsoagr_measurement_t lsm6dsoagr_read_accelerometer(void) {
  //TODO: implement me

  uint16_t x_h = i2c_reg_read(imu_addr, OUT_X_H_A);
  uint16_t x_l = i2c_reg_read(imu_addr, OUT_X_L_A);
  uint16_t y_h = i2c_reg_read(imu_addr, OUT_Y_H_A);
  uint16_t y_l = i2c_reg_read(imu_addr, OUT_Y_L_A);
  uint16_t z_h = i2c_reg_read(imu_addr, OUT_Z_H_A);
  uint16_t z_l = i2c_reg_read(imu_addr, OUT_Z_L_A);

  write_raw_accel_data(x_l, x_h, y_l, y_h, z_l, z_h);

  int16_t x = (int16_t)((x_h << 8) | x_l);
  int16_t y = (int16_t)((y_h << 8) | y_l);
  int16_t z = (int16_t)((z_h << 8) | z_l);


  //convert via .122 mg/LSB -
  lsm6dsoagr_measurement_t measurement = {
    .x_axis = x * .122 / 1000.0,
    .y_axis = y * .122 / 1000.0,
    .z_axis = z * .122 / 1000.0
  };


  return measurement;
}

lsm6dsoagr_measurement_t lsm6dsoagr_read_gyro(void) {
  //TODO: implement me

  uint16_t x_h = i2c_reg_read(imu_addr, OUTX_H_G);
  uint16_t x_l = i2c_reg_read(imu_addr, OUTX_L_G);
  uint16_t y_h = i2c_reg_read(imu_addr, OUTY_H_G);
  uint16_t y_l = i2c_reg_read(imu_addr, OUTY_L_G);
  uint16_t z_h = i2c_reg_read(imu_addr, OUTZ_H_G);
  uint16_t z_l = i2c_reg_read(imu_addr, OUTZ_L_G);

  int16_t x = (int16_t)((x_h << 8) | x_l);
  int16_t y = (int16_t)((y_h << 8) | y_l);
  int16_t z = (int16_t)((z_h << 8) | z_l);


  //convert via .122 mg/LSB -
  lsm6dsoagr_measurement_t measurement = {
    .x_axis = x * 17.50 / 1000,
    .y_axis = y * 17.50 / 1000,
    .z_axis = z * 17.50 / 1000
  };


  return measurement;
}