
#include <stdint.h>

#define RCC_AHBENR     (*(volatile uint32_t *)0x40021014)
#define RCC_APB1ENR    (*(volatile uint32_t *)0x4002101C)

#define GPIOE_MODER    (*(volatile uint32_t *)0x48001000)
#define GPIOE_ODR      (*(volatile uint32_t *)0x48001014)

#define TIM2_CR1       (*(volatile uint32_t *)0x40000000)
#define TIM2_SR        (*(volatile uint32_t *)0x40000010)
#define TIM2_EGR       (*(volatile uint32_t *)0x40000014)
#define TIM2_CNT       (*(volatile uint32_t *)0x40000024)
#define TIM2_PSC       (*(volatile uint32_t *)0x40000028)
#define TIM2_ARR       (*(volatile uint32_t *)0x4000002C)

void delay_500ms(void)
{
    TIM2_CNT = 0;

    TIM2_SR &= ~(1U << 0);

    TIM2_CR1 |= (1U << 0);

    while ((TIM2_SR & (1U << 0)) == 0)
    {
        ;
    }

    TIM2_CR1 &= ~(1U << 0);
}

int main(void)
{
    RCC_AHBENR |= (1U << 21);

    RCC_APB1ENR |= (1U << 0);

    GPIOE_MODER &= ~(3U << 18);
    GPIOE_MODER |= (1U << 18);

    TIM2_CR1 &= ~(1U << 0);

    TIM2_PSC = 7999;

    TIM2_ARR = 499;

    TIM2_EGR = (1U << 0);

    TIM2_SR &= ~(1U << 0);

    while (1)
    {
        GPIOE_ODR |= (1U << 9);

        delay_500ms();

        GPIOE_ODR &= ~(1U << 9);

        delay_500ms();
    }
}

