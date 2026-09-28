#include "uart.h"
#include "gpio.h"
#include "stdio.h"

void UART_Init(USART_TypeDef* pUart, uint32_t baud_rate, char data)
{
   RCC->IOPENR  |= RCC_IOPENR_GPIOAEN_Msk;      // PA2 / PA3
    RCC->APBENR1 |= RCC_APBENR1_USART2EN_Msk;    // USART2

    // Configure pins using your GPIO function
    GPIO_InitAlternateF(GPIOA, 2, 1);
    GPIO_InitAlternateF(GPIOA, 3, 1);

    // Disable USART before configuring BRR
    pUart->CR1 &= ~USART_CR1_UE;

    // Baud
    pUart->BRR = (uint32_t)(SystemCoreClock * 1.0f / baud_rate + 0.5f);

    // Enable USART + RX + TX
    pUart->CR1 |= USART_CR1_UE | USART_CR1_RE | USART_CR1_TE;

    // Clear RX (optional)
    pUart->RQR |= USART_RQR_RXFRQ;
}

void UART_TxByte(USART_TypeDef* pUSART, uint8_t data)
{
     while (!(pUSART->ISR & USART_ISR_TXE_TXFNF));
    pUSART->TDR = data;
}

uint8_t UART_RxByte(USART_TypeDef* pUSART, uint8_t* pByte)
{
    if (pUSART->ISR & USART_ISR_RXNE_RXFNE)
    {
        *pByte = (uint8_t)pUSART->RDR;
        return 1;
    }
    return 0;
}
void UART_TxStr(USART_TypeDef* pUSART, const char str[])  // we can do it both pointer and array 
{
    for (int i = 0; str[i] != '\0'; i++)   // while(str != NULL)     // while(str != '\0')
    {
        while (!(pUSART->ISR & USART_ISR_TXE_TXFNF));
        pUSART->TDR = str[i];
    }
}
void UART_TxBuffer(USART_TypeDef* PUSART, uint8_t* buffer, uint16_t size)
{
    for (uint16_t i = 0; i < size; i++)
  {
    while (!(PUSART->ISR & USART_ISR_TXE_TXFNF));
    PUSART->TDR = buffer[i];
  }
}
void TERM_ClearScreen(USART_TypeDef * pUSART)
{
    UART_TxStr(pUSART, "\033[2J\033[H");
}

/* Move cursor to column/row */
void TERM_GotoXY(USART_TypeDef * pUSART, int iCol, int iRow)
{
    char buffer[32];
    sprintf(buffer, "\033[%d;%dH", iRow, iCol);
    UART_TxStr(pUSART, buffer);
}

/* Move cursor then print string */
void TERM_TxStringXY(USART_TypeDef * pUSART, int iCol, int iRow, char * pStr)
{
    TERM_GotoXY(pUSART, iCol, iRow);
    UART_TxStr(pUSART, pStr);
}


