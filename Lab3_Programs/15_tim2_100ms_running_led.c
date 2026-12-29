#include <stdint.h>

#define RCC_AHBENR     (*(volatile uint32_t *)0x40021014)
#define RCC_APB1ENR    (*(volatile uint32_t *)0x4002101C)

#define GPIOC_MODER    (*(volatile uint32_t *)0x48000800)
#define GPIOC_ODR      (*(volatile uint32_t *)0x48000814)

#define TIM2_CR1       (*(volatile uint32_t *)0x40000000)
#define TIM2_SR        (*(volatile uint32_t *)0x40000010)
#define TIM2_EGR       (*(volatile uint32_t *)0x40000014)
#define TIM2_CNT       (*(volatile uint32_t *)0x40000024)
#define TIM2_PSC       (*(volatile uint32_t *)0x40000028)
#define TIM2_ARR       (*(volatile uint32_t *)0x4000002C)

void delay_100ms(void)
{
    TIM2_CNT = 0;
    TIM2_SR &= ~(1U << 0);
    TIM2_CR1 |= (1U << 0);

    while((TIM2_SR & (1U << 0)) == 0)
    {
        ;
    }

    TIM2_CR1 &= ~(1U << 0);
}

int main(void)
{
    RCC_AHBENR |= (1U << 19);
    RCC_APB1ENR |= (1U << 0);

    GPIOC_MODER &= ~(0xFFFFU << 16);
    GPIOC_MODER |= (0x5555U << 16);

    TIM2_CR1 &= ~(1U << 0);
    TIM2_PSC = 7999;
    TIM2_ARR = 99;
    TIM2_EGR = (1U << 0);

    while(1)
    {
        for(uint32_t i = 8; i <= 15; i++)
        {
            GPIOC_ODR = (1U << i);
            delay_100ms();
        }
    }
}

