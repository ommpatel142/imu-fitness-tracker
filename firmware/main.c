#include <stdio.h>
#include "clock.h"
#include "uart.h"
#include "i2c.h"

static int I2C_Probe(uint8_t addr)
{
  uint32_t timeout = 100000;

  I2C1->CR2 = (addr << 1) | I2C_CR2_AUTOEND | I2C_CR2_START;
  while (!(I2C1->ISR & I2C_ISR_STOPF))
  {
    if (--timeout == 0)
      return -1;
  }

  int found = !(I2C1->ISR & I2C_ISR_NACKF);
  I2C1->ICR = I2C_ICR_NACKCF | I2C_ICR_STOPCF;
  return found;
}

int main(void)
{
  char buffer[64];

  Clock_InitPll(PLL_64MHZ);
  UART_Init(USART2, 115200, 0);
  I2C1_Init();

  while (1)
  {
    UART_TxStr(USART2, "Scanning...\r\n");

    for (uint8_t addr = 0x08; addr < 0x78; addr++)
    {
      int result = I2C_Probe(addr);
      if (result == 1)
      {
        sprintf(buffer, "  Found device at 0x%02X\r\n", addr);
        UART_TxStr(USART2, buffer);
      }
      else if (result == -1)
      {
        sprintf(buffer, "  Timeout at 0x%02X - bus stuck\r\n", addr);
        UART_TxStr(USART2, buffer);
        break;
      }
    }

    UART_TxStr(USART2, "Done\r\n\r\n");
    for (volatile uint32_t i = 0; i < 4000000; i++) { }
  }
}