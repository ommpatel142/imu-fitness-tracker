#include "gpio.h"
#include <stdint.h>

  void GPIO_InitInput(GPIO_TypeDef* pPort, uint16_t pin)
  {
    pPort->MODER &= ~(0b11 << (pin * 2));
  }
  void GPIO_InitOutput(GPIO_TypeDef* pPort, uint16_t pin)
  {
  pPort->MODER &= ~(0b11 << pin*2); 
  pPort->MODER |= 0b01 << pin*2;
  }
  void GPIO_Set(GPIO_TypeDef* pPort, uint16_t pin)
  {
  pPort->ODR |= 1 << pin;
  }
  void GPIO_Clear(GPIO_TypeDef* pPort, uint16_t pin)
  {
    pPort->ODR &= ~(1 << pin);
  }
  void GPIO_Toggle(GPIO_TypeDef* pPort, uint16_t pin)
  {
      pPort->ODR ^= 1 << pin; 
  }
  int GPIO_Read(GPIO_TypeDef* pPort, uint16_t pin)
  {
  if(pPort->IDR & (1<<pin)){
  return 1;
  }
  return 0;
  }
  void GPIO_InitAlternateF(GPIO_TypeDef* pPort, uint16_t pin, uint16_t af)
  {
    pPort->MODER &= ~(0b11 << (pin * 2));
    pPort->MODER |=  (0b10 << (pin * 2));

    if (pin < 8)
    {
        pPort->AFR[0] &= ~(0b1111 << (pin * 4));
        pPort->AFR[0] |=  (af << (pin * 4));
    }
    else
    {
        uint16_t p = pin - 8;
        pPort->AFR[1] &= ~(0b1111 << (p * 4));
        pPort->AFR[1] |=  (af << (p * 4));
    }
  }
  void GPIO_SetSpeed(GPIO_TypeDef* pPort, uint16_t pin, IO_Speed speed)
  {
    pPort->OSPEEDR &= ~(0b11 << (pin * 2));      // clear speed bits
    pPort->OSPEEDR |=  ((uint32_t)speed << (pin * 2)); // set new speed
    }

  void GPIO_SetPullMode(GPIO_TypeDef* pPort, uint16_t pin, IO_PullMode mode)
{
  pPort->PUPDR &= ~(0b11 << (pin * 2));
  pPort->PUPDR |=  (mode << (pin * 2));
}

void GPIO_SetType(GPIO_TypeDef* pPort, uint16_t pin, IO_Type type)
{
  if (type == Type_OpenDrain)
    pPort->OTYPER |= (1 << pin);
  else
    pPort->OTYPER &= ~(1 << pin);
}

void GPIO_I2C_Config(GPIO_TypeDef* pPort, uint16_t pin)
{
  GPIO_InitAlternateF(pPort, pin, 6);        // AF6 = I2C1 on PB8/PB9
  GPIO_SetType(pPort, pin, Type_OpenDrain);
  GPIO_SetPullMode(pPort, pin, PullMode_PullUp);
  GPIO_SetSpeed(pPort, pin, Speed_High);
}
  void Delay_1Ms()
{
    volatile uint32_t delay = 1775;
    while (--delay);
}

// function for x ms
void DelayMs(uint32_t ms)
{
    for (int i = 0; i < ms; i++)
    {
        Delay_1Ms();
    }
}
