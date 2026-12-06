#include <stdint.h>

#define RCC_AHBENR  (*(volatile uint32_t *)0x40021014)
#define GPIOE_MODER (*(volatile uint32_t *)0x48001000)
#define GPIOE_ODR   (*(volatile uint32_t *)0x48001014)

void delay(uint32_t ms)
{
    uint32_t i;

    for (i = 0; i < ms; i++)
    {
        ;
    }
}

int main(void)
{
    RCC_AHBENR |= (1 << 21);
    GPIOE_MODER &= ~0x0000FFFF;
    GPIOE_MODER |= 0x00005555;

    while (1)
    {
        GPIOE_ODR |= 0x00FFU;

        delay(50000);
        GPIOE_ODR &= ~0x00FFU;

        delay(50000);
    }
}

