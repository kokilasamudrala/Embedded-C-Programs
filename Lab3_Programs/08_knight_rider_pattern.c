#include <stdint.h>

#define RCC_AHBENR  (*(volatile uint32_t *)0x40021014)

#define GPIOC_MODER (*(volatile uint32_t *)0x48000800)
#define GPIOC_ODR   (*(volatile uint32_t *)0x48000814)

void delay(uint32_t ms)
{
    uint32_t i;
    for(i = 0; i < ms * 1000; i++)
    {
        ;
    }
}

int main(void)
{
    uint32_t i;

    RCC_AHBENR |= (1<<19);

    GPIOC_MODER &= ~(0xFFFF<<16);
    GPIOC_MODER |= (0x5555<<16);

    while(1)
    {
        for(i = 8; i <= 15; i++)
        {
            GPIOC_ODR &= ~(0xFF<<8);
            GPIOC_ODR |= (1<<i);
            delay(200);
        }

        for(i = 14; i >= 9; i--)
        {
            GPIOC_ODR &= ~(0xFF<<8);
            GPIOC_ODR |= (1<<i);
            delay(200);
        }
    }
}

