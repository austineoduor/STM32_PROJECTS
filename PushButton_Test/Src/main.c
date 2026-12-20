/**
 ******************************************************************************
 * @file           : main.c
 * @author         : A.O.N
 * @brief          : Main program body for push button
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 A.O.N
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

//Configuring Base Registers

#define RCC_BASE (0x40023800)
#define GPIOA_BASE (0x40020000)
#define GPIOC_BASE (0x40020800 )

//Configuring AHB1ENR I/O
#define RCC_AHB1ENR (*((volatile unsigned int* )(RCC_BASE + 0x30)))

//Configuring output Registers for LED output
#define GPIOA_MODER (*((volatile unsigned int* )(GPIOA_BASE + 0x00)))
#define GPIOA_OTYPER (*((volatile unsigned int* )(GPIOA_BASE + 0x04)))
#define GPIOA_OSPEEDR (*((volatile unsigned int* )(GPIOA_BASE + 0x08)))
#define GPIOA_PUPDR (*((volatile unsigned int* )(GPIOA_BASE + 0x0C)))
#define GPIOA_BSRR (*((volatile unsigned int* )(GPIOA_BASE + 0x18)))

//Configuring Input Register for pushButton
#define GPIOC_MODER (*((volatile unsigned int* )(GPIOC_BASE + 0x00)))
#define GPIOC_PUPDR (*((volatile unsigned int* )(GPIOC_BASE + 0x0C)))
#define GPIOC_IDR (*((volatile unsigned int* )(GPIOC_BASE + 0x10)))



int main(void)
{
	//Enabling clock for ports(A & C)
	RCC_AHB1ENR |= (1u << 0);
	RCC_AHB1ENR |= (1u << 2);

	// Setting output pins, PA0 = output, push-pull, Medium speed
	GPIOA_MODER &= ~(3u << 0);
	GPIOA_MODER |= (1u << 0);
	GPIOA_OTYPER &= ~(1u << 0);
	GPIOA_OSPEEDR |= (1u << 0);
	GPIOA_PUPDR &= ~(3u << 0);

	// setting input pins PB0 = input with internal pull-up (button to GND)
	GPIOC_MODER &= ~(3u << (1 * 2));
	//GPIOB_MODER |= (1u << 0);
	GPIOC_PUPDR &= ~(3u << (1 * 2));
//	GPIOC_PUPDR |= (2u << (1 * 2));

	while(1)
	{
		if (GPIOC_IDR & (1u << 1))
		{
			GPIOA_BSRR =(1u << 0);
			for (volatile int i = 0; i < 500000; i++);  // delay
		}
		else
		{
			GPIOA_BSRR = (1u << (0+16));
			for (volatile int i = 0; i < 2000000; i++);  // delay
		}
	}



}
