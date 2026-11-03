#include <stdio.h>
#include "clock.h"
#include "uart.h"
#include "i2c.h"

#define MPU_ADDR   0x68
#define WHO_AM_I   0x75

int main(void)
{
  char buffer[64];
  uint8_t id = 0;

  Clock_InitPll(PLL_64MHZ);
  UART_Init(USART2, 115200, 0);
  I2C1_Init();

  while (1)
  {
    if (I2C_ReadRegs(I2C1, MPU_ADDR, WHO_AM_I, &id, 1) == 0)
      sprintf(buffer, "WHO_AM_I = 0x%02X\r\n", id);
    else
      sprintf(buffer, "I2C error: no response\r\n");

    UART_TxStr(USART2, buffer);
    for (volatile uint32_t i = 0; i < 2000000; i++) { }
  }
}