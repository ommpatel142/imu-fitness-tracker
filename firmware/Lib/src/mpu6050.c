#include "mpu6050.h"
#include "i2c.h"

#define REG_PWR_MGMT_1    0x6B
#define REG_ACCEL_XOUT_H  0x3B
#define REG_WHO_AM_I      0x75

int MPU6050_Init(void)
{
  uint8_t id;

  if (I2C_ReadRegs(I2C1, MPU6050_ADDR, REG_WHO_AM_I, &id, 1))
    return -1;

  // Wake up from sleep, use gyro X as clock source
  if (I2C_WriteReg(I2C1, MPU6050_ADDR, REG_PWR_MGMT_1, 0x01))
    return -1;

  return 0;
}

int MPU6050_Read(MPU6050_Data* data)
{
  uint8_t raw[14];

  if (I2C_ReadRegs(I2C1, MPU6050_ADDR, REG_ACCEL_XOUT_H, raw, 14))
    return -1;

  data->ax = (int16_t)((raw[0]  << 8) | raw[1]);
  data->ay = (int16_t)((raw[2]  << 8) | raw[3]);
  data->az = (int16_t)((raw[4]  << 8) | raw[5]);
  // raw[6], raw[7] = temperature (not used)
  data->gx = (int16_t)((raw[8]  << 8) | raw[9]);
  data->gy = (int16_t)((raw[10] << 8) | raw[11]);
  data->gz = (int16_t)((raw[12] << 8) | raw[13]);

  return 0;
}