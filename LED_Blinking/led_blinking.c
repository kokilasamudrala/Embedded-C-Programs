#include <stdint.h>

#define RCC_BASE 0x40021000
#define RCC_AHBENR (*(volatile uint32_t *)(RCC_BASE+0x14))

#define GPIOA_BASE 0x48000000
#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE+0x00))
#define GPIOA_ODR (*(volatile uint32_t *)(GPIOA_BASE+0x14))

#define PORTA_EN 17

void delay(void)
{
    for(volatile uint32_t loop=0; loop<100000; loop++)
    {
    }
}

int main(void)
{
    RCC_AHBENR |= (1U << PORTA_EN);

    GPIOA_MODER &= ~(3U << 0);
    GPIOA_MODER |= (1U << 0);

    while(1)
    {
        GPIOA_ODR |= (1U << 0);
        delay();

        GPIOA_ODR &= ~(1U << 0);
        delay();
    }
}
