#ifndef I2C_H
#define I2C_H

#include "stm32g0b1xx.h"

void I2C1_Init(void);
int  I2C_WriteReg(I2C_TypeDef* pI2C, uint8_t addr, uint8_t reg, uint8_t data);
int  I2C_ReadRegs(I2C_TypeDef* pI2C, uint8_t addr, uint8_t reg, uint8_t* buffer, uint8_t len);

#endif /* I2C_H */