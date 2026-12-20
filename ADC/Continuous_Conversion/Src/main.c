/**
 ******************************************************************************
 * @file           : Continuous conversion
 * @author         : Austine
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 Austine.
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
volatile uint16_t voltage = 0;

void GPIOA_Init(void){
	//enable clock for GPIOA
	RCC->AHB1ENR |=(1U << 0);

	// Configure PA0 as MODER=3 analog, PUPDR=0 ,OSPEEDR=1MEDIUM,
	GPIOA->MODER &= ~(3U << 0);
	GPIOA->MODER |= (3U << 0);
	GPIOA->OSPEEDR &=~(3U << 0);
	GPIOA->OSPEEDR |= (1U << 0);
	GPIOA->PUPDR &=~(3U << 0);

}

void ADC_Init(void){
	//Enable clock for ADC1 bit 8
	RCC->APB2ENR |= (1U << 8);

	// Configure ADC clock pre-scaler
	ADC123_COMMON->CCR &= ~(1U << 16);
	ADC123_COMMON->CCR |= (1U << 16);

	//Set Sampling Time SMPR2
	ADC1->SMPR2 &= ~(7U << 0);
	ADC1->SMPR2 |=(4U << 0);

	// Clear cr1 and cr2
	// In cr2 EOCS and ALGN will be enabled
	ADC1->CR1 = 0;
	ADC2->CR2 = 0;

	//Set Length conversion sequence L=N-1,N=1, L=0
	ADC1->SQR1 &= ~(15U << 20);


	//Set Sequence of conversion(Rank1 only)
	ADC1->SQR3 &= ~(31U << 0);

	//Enable continuous conversion
	ADC1-> CR2 |= (1U << 1);
	//Enable ADC1
	ADC1->CR2 |= (1U << 0);

	for(volatile uint16_t i = 0; i <= 1000; i++){
		__NOP();
	}
	ADC1->CR2 |= (1U << 30);

}

uint16_t ADC_Read(void){
	//Check EOCS flag, Read Data in DR and returns Data
	while (!(ADC1->SR & (1U << 1))){}

	return(ADC1->DR & 0X0FFF);
}

uint16_t voltConv(uint16_t data){
	// Get voltage equivalent
	return((data*3.3)/4095);
}

int main(void)
{
	GPIOA_Init();
	ADC_Init();

    /* Loop forever */
	while(1){
		adc_value = ADC_Read();
		voltage = voltConv(adc_value);
	}
}
