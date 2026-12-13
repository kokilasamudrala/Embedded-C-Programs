#include<stdint.h>
#define RCC_AHBENR (*(volatile uint32_t *)0x40021014)
#define GPIOE_MODER (*(volatile uint32_t *)0x48001000)
#define GPIOE_ODR (*(volatile uint32_t *)0x48001014)

void delay(uint32_t ms)
{
	uint32_t i;
	for(i=0;i<ms;i++)
	{
		;
	}
}

int main(void)
{
	RCC_AHBENR |=(1<<21);
	GPIOE_MODER &=~(0xFFFF<<16);
	GPIOE_MODER |=0x55550000;

	while(1)
	{
		GPIOE_ODR&=~(0xFF<<8);
		GPIOE_ODR |=0xAA<<8;
		delay(500);
		GPIOE_ODR&=~(0xFF<<8);
		GPIOE_ODR |=(0x55<<8);
		delay(500);

	}
}

