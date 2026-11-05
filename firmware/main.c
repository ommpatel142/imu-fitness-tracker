#include <stdio.h>
#include "clock.h"
#include "uart.h"
#include "i2c.h"
#include "mpu6050.h"

int main(void)
{
  char buffer[64];
  MPU6050_Data data;

  Clock_InitPll(PLL_64MHZ);
  UART_Init(USART2, 115200, 0);
  I2C1_Init();

  if (MPU6050_Init())
  {
    UART_TxStr(USART2, "MPU6050 not found\r\n");
    while (1) { }
  }

  UART_TxStr(USART2, "ax,ay,az,gx,gy,gz\r\n");

  while (1)
  {
    if (MPU6050_Read(&data) == 0)
    {
      sprintf(buffer, "%d,%d,%d,%d,%d,%d\r\n",
              data.ax, data.ay, data.az, data.gx, data.gy, data.gz);
      UART_TxStr(USART2, buffer);
    }
    for (volatile uint32_t i = 0; i < 200000; i++) { }
  }
}