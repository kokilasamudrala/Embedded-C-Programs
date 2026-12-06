#include <stdint.h>

#define RCC_AHBENR  (*(volatile uint32_t *)0x40021014)
#define GPIOA_MODER (*(volatile uint32_t *)0x48000000)
#define GPIOA_ODR   (*(volatile uint32_t *)0x48000014)

void delay(uint32_t ms)
{
    uint32_t i;

    for(i = 0; i < ms; i++)
    {
        ;
    }
}

int main(void)
{
    RCC_AHBENR |= (1 << 17);

    GPIOA_MODER &= ~(0x0000FFFF);
    GPIOA_MODER |= 0x00005555;

    while(1)
    {
        GPIOA_ODR |= 0x00FF;
        delay(50000);

        GPIOA_ODR &= ~(0x00FF);
        delay(50000);
    }
}
