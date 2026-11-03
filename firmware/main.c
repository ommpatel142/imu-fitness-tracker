/*********************************************************************
*                    SEGGER Microcontroller GmbH                     *
*                        The Embedded Experts                        *
**********************************************************************

-------------------------- END-OF-HEADER -----------------------------

File    : main.c
Purpose : Generic application start

*/

#include <stdio.h>
#include "clock.h"
#include "gpio.h"
#include "timer.h"
#include "uart.h"
#include "i2c.h"



/*********************************************************************
*
*       main()
*
*  Function description
*   Application entry point.
*/

int main(void)
{
  char buffer[64];
  int16_t ax = 0, ay = 0, az = 16384;
  int16_t gx = 0, gy = 0, gz = 0;
  int16_t step = 400;

  Clock_InitPll(PLL_64MHZ);
  UART_Init(USART2, 115200, 0);

  UART_TxStr(USART2, "ax,ay,az,gx,gy,gz\r\n");

  while (1)
  {
    ax += step;
    if (ax > 8000 || ax < -8000)
      step = -step;

    gy = ax / 4;

    sprintf(buffer, "%d,%d,%d,%d,%d,%d\r\n", ax, ay, az, gx, gy, gz);
    UART_TxStr(USART2, buffer);

    for (volatile uint32_t i = 0; i < 200000; i++) { }
  }
}


/*************************** End of file ****************************/
