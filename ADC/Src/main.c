/**
 ******************************************************************************
 * @file           : main.c
 * @author         : AUSTINE
 * @brief          : ADC_Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

#include <stdint.h>
#include <stm32f446xx.h>

volatile uint16_t adc_value = 0;

void GPIOA_Init(void){
	/* enable AHB1ENR Clock for GPIOA*/
	RCC->AHB1ENR |= (1U << 0);
	// Enable GPIO PA0 for input as analog
	GPIOA->MODER &=~(3U << 0);
	GPIOA->MODER |=(3U << 0);
	//Disable pull-up/pull-down
	GPIOA->PUPDR &=~(3U << 0);
}

void ADC_Init(void){
	//Enable ADC APBENR clock
	RCC->APB2ENR |= (1U << 8);
	//Set Pre-scaler for ADC PSCLK2/4

	ADC123_COMMON->CCR &=~(3U << 16);
	ADC123_COMMON->CCR &=~(1U << 16);
	//Set conversion resolution 12 and disable scan mode
	ADC1->CR1 = 0;
	//Enable single conversion and align right
	ADC1->CR2 = 0;

	//Set sampling time for channel0
	ADC1->SMPR2 &=~(7U << 0);
	ADC1->SMPR2 |=(4U << 0);

	//Set sequence length L = N-1
	//1-1=0
	ADC1->SQR1 &=~(15U << 20);

	//Set sequence of conversion channel
	ADC1->SQR3 &= ~(3U << 0);
	ADC1->SQR3 |= (0U << 0);

	//Enable ADC1
	ADC1->CR2 =(1U << 0);

	for(volatile uint32_t i = 0;i <=1000; i++){
		__NOP();
	}

}

uint16_t ADC_Read(void){
	//Start the conversion
	ADC1->CR2 |= (1U << 30);

	while(!(ADC1->SR & (1U<<1))){
		//wait doing nothing, this waits CPU time
	}
	return ((uint16_t)ADC1->DR & 0X0FFF);
}

int main(void)
{
	GPIOA_Init();
	ADC_Init();
    /* Loop forever */
	while(1){
		adc_value = ADC_Read();
	}
}
