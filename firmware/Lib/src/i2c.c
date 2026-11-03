#include "i2c.h"
#include "gpio.h"

static int I2C_WaitFlag(I2C_TypeDef* pI2C, uint32_t flag)
{
  uint32_t timeout = 100000;
  while (!(pI2C->ISR & flag))
  {
    if (pI2C->ISR & I2C_ISR_NACKF)
    {
      pI2C->ICR = I2C_ICR_NACKCF | I2C_ICR_STOPCF;
      return -1;
    }
    if (--timeout == 0)
      return -1;
  }
  return 0;
}

void I2C1_Init(void)
{
  RCC->IOPENR  |= RCC_IOPENR_GPIOBEN;
  RCC->APBENR1 |= RCC_APBENR1_I2C1EN;

  GPIO_I2C_Config(GPIOB, 8);   // SCL - D15
  GPIO_I2C_Config(GPIOB, 9);   // SDA - D14

  I2C1->CR1 &= ~I2C_CR1_PE;
  I2C1->TIMINGR = 0xF0420F13;  // 100 kHz @ 64 MHz
  I2C1->CR1 |= I2C_CR1_PE;
}

int I2C_WriteReg(I2C_TypeDef* pI2C, uint8_t addr, uint8_t reg, uint8_t data)
{
  pI2C->CR2 = (addr << 1) | (2 << I2C_CR2_NBYTES_Pos) | I2C_CR2_AUTOEND | I2C_CR2_START;

  if (I2C_WaitFlag(pI2C, I2C_ISR_TXIS)) return -1;
  pI2C->TXDR = reg;
  if (I2C_WaitFlag(pI2C, I2C_ISR_TXIS)) return -1;
  pI2C->TXDR = data;

  if (I2C_WaitFlag(pI2C, I2C_ISR_STOPF)) return -1;
  pI2C->ICR = I2C_ICR_STOPCF;
  return 0;
}

int I2C_ReadRegs(I2C_TypeDef* pI2C, uint8_t addr, uint8_t reg, uint8_t* buffer, uint8_t len)
{
  pI2C->CR2 = (addr << 1) | (1 << I2C_CR2_NBYTES_Pos) | I2C_CR2_START;

  if (I2C_WaitFlag(pI2C, I2C_ISR_TXIS)) return -1;
  pI2C->TXDR = reg;
  if (I2C_WaitFlag(pI2C, I2C_ISR_TC)) return -1;

  pI2C->CR2 = (addr << 1) | (len << I2C_CR2_NBYTES_Pos) | I2C_CR2_RD_WRN
            | I2C_CR2_AUTOEND | I2C_CR2_START;

  for (uint8_t i = 0; i < len; i++)
  {
    if (I2C_WaitFlag(pI2C, I2C_ISR_RXNE)) return -1;
    buffer[i] = pI2C->RXDR;
  }

  if (I2C_WaitFlag(pI2C, I2C_ISR_STOPF)) return -1;
  pI2C->ICR = I2C_ICR_STOPCF;
  return 0;
}