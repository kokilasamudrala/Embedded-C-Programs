#include <stdint.h>

#define RCC_AHBENR  (*(volatile uint32_t *)0x40021014)
#define GPIOC_MODER (*(volatile uint32_t *)0x48000800)
#define GPIOC_ODR   (*(volatile uint32_t *)0x48000814)

void delay(uint32_t ms)
{
    volatile uint32_t i;
    for(i = 0; i < ms * 1000; i++);
}

int main(void)
{
    uint32_t i;

    RCC_AHBENR |= (1<<19);

    GPIOC_MODER &= ~(0xFFFF0000);
    GPIOC_MODER |= 0x55550000;

    while(1)
    {
        for(i = 8; i <= 15; i++)
        {
            GPIOC_ODR &= ~(0xFF<<8);

            GPIOC_ODR |= (1<<i);

            delay(200);
        }
    }
}

