#include <stdint.h>

#define RCC_AHBENR   (*(volatile uint32_t *)0x40021014)
#define GPIOB_MODER  (*(volatile uint32_t *)0x48000400)
#define GPIOB_IDR    (*(volatile uint32_t *)0x48000410)
#define GPIOC_MODER  (*(volatile uint32_t *)0x48000800)
#define GPIOC_ODR    (*(volatile uint32_t *)0x48000814)

int main()
{
    RCC_AHBENR |= (1<<18) | (1<<19);

    GPIOC_MODER &= ~(0xFFFF0000);
    GPIOC_MODER |=  (0x55550000);

    GPIOB_MODER &= ~(3<<0);

    while(1)
    {
        if((GPIOB_IDR & (1<<0)) == 0)
        {
            GPIOC_ODR |= (0xFF<<8);
        }
        else
        {
            GPIOC_ODR &= ~(0xFF<<8);
        }
    }
}

