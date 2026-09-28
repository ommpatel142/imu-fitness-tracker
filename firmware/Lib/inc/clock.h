//******************
//Clock Library
//
// CREATED: Sept/24/2024, by Carlos Estay
//
// FILE: clock.h
//
//
#include "stm32g0b1xx.h"

#ifndef CLOCK_H
#define CLOCK_H

#define RCC_CFGR_SW_PLL RCC_CFGR_SW_1 //PLL as system clock
/*  
  PLL_CLK = PLL_IN x (N / M) / R 
  Minumum R = 2

  R and M factor must subtract 1 as 0 means setting 1
*/
typedef enum PllRangeTypedef__
{                                                                                                     // PLL_IN   N   M   R
    PLL_16MHZ = (3-1)<<RCC_PLLCFGR_PLLR_Pos | 12<<RCC_PLLCFGR_PLLN_Pos | (4-1)<<RCC_PLLCFGR_PLLM_Pos, // 16 x 12 /4 /3 = 16
    PLL_20MHZ = (3-1)<<RCC_PLLCFGR_PLLR_Pos | 15<<RCC_PLLCFGR_PLLN_Pos | (4-1)<<RCC_PLLCFGR_PLLM_Pos, // 16 x 15 /4 /3 = 20
    PLL_24MHZ = (3-1)<<RCC_PLLCFGR_PLLR_Pos | 18<<RCC_PLLCFGR_PLLN_Pos | (4-1)<<RCC_PLLCFGR_PLLM_Pos, // 16 x 18 /4 /3 = 24
    PLL_32MHZ = (2-1)<<RCC_PLLCFGR_PLLR_Pos | 16<<RCC_PLLCFGR_PLLN_Pos | (4-1)<<RCC_PLLCFGR_PLLM_Pos, // 16 x 16 /4 /2 = 32
    PLL_40MHZ = (2-1)<<RCC_PLLCFGR_PLLR_Pos | 15<<RCC_PLLCFGR_PLLN_Pos | (3-1)<<RCC_PLLCFGR_PLLM_Pos, // 16 x 15 /3 /2 = 40
    PLL_48MHZ = (2-1)<<RCC_PLLCFGR_PLLR_Pos | 18<<RCC_PLLCFGR_PLLN_Pos | (3-1)<<RCC_PLLCFGR_PLLM_Pos, // 16 x 18 /3 /2 = 48
    PLL_50MHZ = (4-1)<<RCC_PLLCFGR_PLLR_Pos | 25<<RCC_PLLCFGR_PLLN_Pos | (2-1)<<RCC_PLLCFGR_PLLM_Pos, // 16 x 25 /2 /4 = 50
    PLL_60MHZ = (2-1)<<RCC_PLLCFGR_PLLR_Pos | 15<<RCC_PLLCFGR_PLLN_Pos | (2-1)<<RCC_PLLCFGR_PLLM_Pos, // 16 x 15 /2 /2 = 60
    PLL_64MHZ = (3-1)<<RCC_PLLCFGR_PLLR_Pos | 24<<RCC_PLLCFGR_PLLN_Pos | (2-1)<<RCC_PLLCFGR_PLLM_Pos  // 16 x 24 /2 /3 = 64
}PllRange;  


typedef enum MCO_DivTpedef__
{
    MCO_Div1 = 0U << 28,
    MCO_Div2 = 1U << 28,
    MCO_Div4 = 2U << 28,
    MCO_Div8 = 3U << 28,
    MCO_Div16 = 4U << 28,
    MCO_Div128 = 7U << 28
}MCO_Div;

typedef enum MCO_SelectTpedef__
{
    MCO_Sel_None = 0U << 24,
    MCO_Sel_SYSCLK = 1U << 24,
    MCO_Sel_HSI48 = 2U << 24,
    MCO_Sel_HSI16 = 3U << 24,
    MCO_Sel_HSE = 4U << 24,
    MCO_Sel_PLL = 5U << 24,
    MCO_Sel_LSI = 6U << 24,
    MCO_Sel_LSE = 7U << 24
}MCO_Select;


void Clock_InitPll(PllRange);
void Clock_EnableOutput(MCO_Select, MCO_Div);
  
#endif /* CLOCK_H */