#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

#define MPU6050_ADDR  0x68

typedef struct
{
  int16_t ax, ay, az;
  int16_t gx, gy, gz;
} MPU6050_Data;

int MPU6050_Init(void);
int MPU6050_Read(MPU6050_Data* data);

#endif /* MPU6050_H */