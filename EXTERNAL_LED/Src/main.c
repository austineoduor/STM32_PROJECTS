

#include <stdint.h>



/*Setting Base Addresses for RCC AND GPIOA*/

#define RCC_BASE 0x40023800
#define GPIOA_BASE 0x40020000

/*Initialing Registers  offset*/

#define RCC_AHB1ENR  (*((volatile unsigned int* ) (RCC_BASE + 0x30)))
#define GPIOA_MODER (*((volatile unsigned int* ) (GPIOA_BASE + 0x00)))
#define GPIOA_OTYPER (*((volatile unsigned int* ) (GPIOA_BASE + 0x04)))
#define GPIOA_OSPEEDR (*((volatile unsigned int* ) (GPIOA_BASE + 0x08)))
#define GPIOA_PUPDR (*((volatile unsigned int* ) (GPIOA_BASE + 0x0C)))
#define GPIOA_BSRR (*((volatile unsigned int* ) (GPIOA_BASE + 0x18)))

/*Main function*/

int main(void)
{
	/*Enable GPIOA clock for I/O*/
	RCC_AHB1ENR |=(1 << 0);

	/*--- Configure PA1 as push-pull output, high speed, no pull ---*/
	GPIOA_MODER &= ~(1u << 0);
	GPIOA_MODER |=(1u << 0);
	GPIOA_OTYPER &= ~(1u << 0);
	GPIOA_OSPEEDR |=(1u << 0);
	GPIOA_PUPDR &= ~(3u << 0);

	while (1)
	{
		volatile int i;
		GPIOA_BSRR = (1u << 0);

		for (i = 0; i <=1000000; i++) {}

		GPIOA_BSRR = (1u << (0+16));

		for (i = 0; i <= 1000000; i++) {}
	}
}
