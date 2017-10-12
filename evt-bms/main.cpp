/*
 * file: main.cpp
 * purpose: Entry point of execution for the EVT BMS firmware application.
 */

#include <stm32f3xx.h>
#include <stm32f334x8.h>

int main()
{
   // set up clocks
   // wait until the internal oscillator is ready
//   while(!READ_BIT(RCC->CR, RCC_CR_HSIRDY))
//   {
//      asm("nop\r\n");
//   }
   // then enable it
   SET_BIT(RCC->CR, RCC_CR_HSION);
   // enable the PLL
   SET_BIT(RCC->CR, RCC_CR_PLLON);
   // configure PLL source as HSI/2
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_PLLSRC);
   // multiply the PLL input by 2 (equals HSI/2*2 = HSI)
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_PLLMUL_3);
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_PLLMUL_2);
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_PLLMUL_1);
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_PLLMUL_0);

   // sysclock is sourced from pllclk
   SET_BIT(RCC->CFGR, RCC_CFGR_SW_1);
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_SW_0);
   // do not divide for HCLK
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_HPRE_3);
   // do not divide for PCLK1
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_PPRE1_2);
   // do not divide for PCLK2
   CLEAR_BIT(RCC->CFGR, RCC_CFGR_PPRE2_2);
   // set the flash latency (depends on clock period)
   CLEAR_BIT(FLASH->ACR, FLASH_ACR_LATENCY_2);
   CLEAR_BIT(FLASH->ACR, FLASH_ACR_LATENCY_1);
   CLEAR_BIT(FLASH->ACR, FLASH_ACR_LATENCY_0);

   // set up GPIO
   // set one to input
   CLEAR_BIT(GPIOC->MODER, GPIO_MODER_MODER13_0);
   CLEAR_BIT(GPIOC->MODER, GPIO_MODER_MODER13_1);
   // set another to output
   SET_BIT(GPIOA->MODER, GPIO_MODER_MODER5_0);
   CLEAR_BIT(GPIOA->MODER, GPIO_MODER_MODER5_1);
   // set output to push-pull
   CLEAR_BIT(GPIOA->OTYPER, GPIO_OTYPER_OT_5);
   // set input with pull-up
   SET_BIT(GPIOC->PUPDR, GPIO_PUPDR_PUPDR13_1);
   CLEAR_BIT(GPIOC->PUPDR, GPIO_PUPDR_PUPDR13_0);

   // enable GPIOA and GPIOC clock
   SET_BIT(RCC->AHBENR, RCC_AHBENR_GPIOAEN);
   SET_BIT(RCC->AHBENR, RCC_AHBENR_GPIOCEN);

   SET_BIT(GPIOA->ODR, GPIO_ODR_5);

   while (true)
   {
      // read button
      if (!READ_BIT(GPIOC->IDR, GPIO_IDR_13))
      {
         // if button pressed, turn on LED
         SET_BIT(GPIOA->ODR, GPIO_ODR_5);
      }
      else
      {
         // else turn off LED
         CLEAR_BIT(GPIOA->ODR, GPIO_ODR_5);
      }
   }
}