/*********************************************************************
*                    SEGGER Microcontroller GmbH                     *
*                        The Embedded Experts                        *
**********************************************************************

-------------------------- END-OF-HEADER -----------------------------

File    : clock.c
Purpose : Clock library source

*/

#include "clock.h"
#include "gpio.h"

void Clock_InitPll(PllRange range)
{
    FLASH->ACR &= ~FLASH_ACR_LATENCY;     //Clear latency settings
  FLASH->ACR |= FLASH_ACR_LATENCY_1;    //2 wait states
  FLASH->ACR |= FLASH_ACR_PRFTEN; // Enable instruction prefetch
  
  RCC->CR |= RCC_CR_HSION;
  while(!(RCC->CR & RCC_CR_HSIRDY));

  RCC-> CFGR &= ~RCC_CFGR_SW;
  while((RCC->CFGR & RCC_CFGR_SWS) != 0){}

    //PLL Configuration/
    RCC->CR &= ~RCC_CR_PLLON;                                   // 1. Disable PLL
    while (RCC->CR & RCC_CR_PLLRDY);                            // 2. Wait for PLL to be fully disabled

    RCC->PLLCFGR = range | RCC_PLLCFGR_PLLSRC_HSI;              // 3. Write PLLRange and HSI source

    RCC->CR |= RCC_CR_PLLON;                                    // 4. Enable PLL again
    while (!(RCC->CR & RCC_CR_PLLRDY));                         // 5. Wait until PLL is locked

    RCC->PLLCFGR |= RCC_PLLCFGR_PLLREN;    // 6. Enable PLL peripherals and PLLR outputs

    //At this point, the PLL is fully configured/
    RCC->CFGR &= ~RCC_CFGR_SW;                                  // Clear clock switch bits
    RCC->CFGR |= RCC_CFGR_SW_PLL;                               // 7. Set PLL as System Clock

    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_1);     // Wait until PLL is system clock

    SystemCoreClockUpdate();
}

void Clock_EnableOutput(MCO_Select source, MCO_Div div)
{
    /* Enable GPIOA for PA8 */
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;

    /* Enable MCO on pin PA8 */
    GPIO_InitAlternateF(GPIOA, 8, 0);

    /* Enable MCO line */
    RCC->CFGR &= ~RCC_CFGR_MCOSEL;   // Clear MCOSEL
    RCC->CFGR |= source;             // Select clock source

    /* Clock output prescale */
    RCC->CFGR &= ~RCC_CFGR_MCOPRE;   // Clear MCOPRE
    RCC->CFGR |= div;                // Set divider
}

/*************************** End of file ****************************/