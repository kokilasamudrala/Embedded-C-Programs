#define RCC_AHBENR  (*(volatile uint32_t *)0x40021014)
#define GPIOC_MODER (*(volatile uint32_t *)0x48000800)
#define GPIOC_ODR   (*(volatile uint32_t *)0x48000814)

void delay(uint32_t ms)
{
    volatile uint32_t i;
    for(i = 0; i < ms; i++);
}

int main()
{
    RCC_AHBENR |= (1<<19);

    GPIOC_MODER &= ~(0xFFFF0000);
    GPIOC_MODER |=  (0x55550000);

    while(1)
    {
        GPIOC_ODR |= (0xFF<<8);
        delay(1000);

        GPIOC_ODR &= ~(0xFF<<8);
        delay(1000);
    }
}

