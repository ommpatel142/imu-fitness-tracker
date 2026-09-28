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


/*********************************************************************
*
*       main()
*
*  Function description
*   Application entry point.
*/

int main(void) {
Clock_InitPll(PLL_64MHZ);  //Run the chip at 64 MHz
UART_Init(USART2, 115200, 0);

   while (1){
      UART_TxStr(USART2, "Hello from Nucleo!\r\n");
        for (volatile uint32_t i = 0; i < 2000000; i++) { }   // rough delay
   }

}


/*************************** End of file ****************************/
