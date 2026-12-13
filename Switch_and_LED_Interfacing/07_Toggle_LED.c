#include <stdint.h>

#define RCC_AHBENR (*(volatile uint32_t *)0x40021014)

#define GPIOA_MODER (*(volatile uint32_t *)0x48000000)
#define GPIOA_IDR   (*(volatile uint32_t *)0x48000010)

#define GPIOE_MODER (*(volatile uint32_t *)0x48001000)
#define GPIOE_ODR   (*(volatile uint32_t *)0x48001014)

void delay(uint32_t ms)
{
    uint32_t i;
    for(i=0; i<ms; i++)
    {
        ;
    }
}

int main(void)
{
    RCC_AHBENR |= (1<<17) | (1<<21);

    GPIOA_MODER &= ~(3<<0);

    GPIOE_MODER &= ~(3<<18);
    GPIOE_MODER |= (1<<18);

    while(1)
    {
        if(GPIOA_IDR & (1<<0))
        {
            delay(20);

            if(GPIOA_IDR & (1<<0))
            {
                GPIOE_ODR ^= (1<<9);

                while(GPIOA_IDR & (1<<0));
            }
        }
    }
}
