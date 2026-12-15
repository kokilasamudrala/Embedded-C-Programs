#include <stdint.h>

#define RCC_AHBENR  (*(volatile uint32_t *)0x40021014)
#define GPIOC_MODER (*(volatile uint32_t *)0x48000800)
#define GPIOC_ODR   (*(volatile uint32_t *)0x48000814)

void delay(uint32_t ms)
{
    uint32_t i;
    for(i = 0; i < ms; i++);
}

int main(void)
{
    RCC_AHBENR |= (1 << 19);

    GPIOC_MODER &= ~(3<<16);
    GPIOC_MODER |= 1<<16;

    while(1)
    {
        GPIOC_ODR |= 1<<8;
        delay(500);

        GPIOC_ODR &= ~(1<<8);
        delay(500);
    }
}

