//******************************************************************************
// Timer / PWM Library Implementation
//
// COURSE:  CMPE1250
// NAME:    ________________
// DATE:    ________________
//
// FILE:    timer.c
// NOTES:   This library assumes the peripheral clocks have been enabled 
//          in RCC prior to calling these functions (e.g., in HAL_Init()).
//******************************************************************************

#include "timer.h"

/**
 * @brief  Configures the timer timebase (PSC and ARR).
 * @param  timer: Pointer to the timer peripheral (e.g., TIM6, TIM7)
 * @param  psc: Prescaler value
 * @param  period: Auto-reload value (ARR)
 */
void Timer_Init(TIM_TypeDef * timer, uint16_t psc, uint16_t period)
{
    // Set the Prescaler (PSC) register
    timer->PSC = psc;
    
    // Set the Auto-reload (ARR) register
    timer->ARR = period;
    
    // Trigger an Update Event (UG bit) to load the PSC and ARR 
    // values into the shadow registers immediately.
    timer->EGR |= TIM_EGR_UG;
    
    // The UG bit sets the Update Interrupt Flag (UIF) in the SR.
    // Clear the UIF flag now so the timer doesn't start with a pending event.
    timer->SR &= ~TIM_SR_UIF;
}

/**
 * @brief  Enables or Disables the timer counter.
 * @param  en: 1 to start, 0 to stop.
 */
void Timer_SetEnable(TIM_TypeDef * timer, uint16_t en)
{
    // Modify the CEN bit in the Control Register 1 (CR1)
    // Use bitwise OR to set, and bitwise AND with NOT to clear.
    if (en)
        timer->CR1 |= TIM_CR1_CEN;
    else
        timer->CR1 &= ~TIM_CR1_CEN;
}

/**
 * @brief  Configures the timer for a 1ms tick rate.
 * @note   This should work for any System Clock Speed
 */
void Timer_SetmsTick(TIM_TypeDef * pTimer)
{
    // Calculate the PSC needed for 1ms.
    Timer_Init(pTimer, SystemCoreClock / 1000 - 1, 1 - 1);
}

/**
 * @brief  Configures the timer for a 1us tick rate.
 */
void Timer_SetusTick(TIM_TypeDef * pTimer)
{
    // Calculate the PSC needed for 1us.
    Timer_Init(pTimer, SystemCoreClock / 1000000 - 1, 1 - 1);
}

/**
 * @brief  Checks the Update Interrupt Flag (UIF).
 * @return 1 if a rollover occurred (flag set), 0 otherwise.
 * @note   This function MUST clear the flag if it is found to be set.
 */
uint8_t Timer_PollUIF(TIM_TypeDef * pTimer)
{
    // Check if the UIF bit in the Status Register (SR) is 1.
    if (pTimer->SR & TIM_SR_UIF)
    {
        // IF SET:
        // 1. Clear the UIF bit in the SR.
        pTimer->SR &= ~TIM_SR_UIF;

        // 2. Return 1.
        return 1;
    }
    
    // ELSE:
    // Return 0.
    return 0;
}

/**
 * @brief  Creates a blocking delay.
 * @param  ticks: Number of ms/us to wait (depending on timer config).
 */
void Timer_DelayTicks(TIM_TypeDef * pTimer, uint16_t ticks)
{
    // 1. Modify the Auto-Reload Register (ARR) to match the requested ticks.
    // Remember the hardware counts from 0, so account for the off-by-one!
    pTimer->ARR = ticks - 1;
    
    // 2. Force an Update Event (UG bit in EGR) to reset the counter 
    // and immediately load the new ARR value into the shadow register.
    pTimer->EGR |= TIM_EGR_UG;
    
    // 3. Forcing the update just set the UIF flag in the Status Register (SR).
    // Clear it now so we can accurately detect when the actual delay finishes.
    pTimer->SR &= ~TIM_SR_UIF;
    
    // 4. Wait in a blocking while-loop until the hardware sets the 
    // UIF flag in the Status Register (SR), indicating the time has elapsed.
    while (!(pTimer->SR & TIM_SR_UIF));
    
    // 5. Clear the UIF flag again before exiting the function if you like to have it clean 
    // for the next time we use the timer.
    pTimer->SR &= ~TIM_SR_UIF;
}