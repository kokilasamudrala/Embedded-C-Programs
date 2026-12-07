#include <stdint.h>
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
	uint32_t i;
	RCC_AHBENR |=(1<<21);
    GPIOE_MODER &=~(0xFFFF0000);
    GPIOE_MODER |=0X55550000;

    while(1)
           {
               for(i=8;i<=15;i++)
               {
               	GPIOE_ODR=1<<i;
               	delay(300000);
               }
               for(i=15;i>=8;i--)
               {
               	GPIOE_ODR&=~(1<<i);
               	delay(300000);
               }
           }
 }




