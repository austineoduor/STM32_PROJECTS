Complete Single Conversion Sequence
Steps

Initialization
1. Enable GPIOA clock.  AHB1ENR
2. Configure PA0 as analog.
3. Enable ADC1 clock. APB1ENR
4. Configure ADC prescaler. ADC123_COMMON->CCR
5. Configure ADC sampling time. ADC1->SMPR2
6. Select Channel 0 as Rank 1.  SQR1
7. Configure one conversion in the sequence. SQR3
8. Enable ADC1. CR2

Conversion

1. Set SWSTART. 
2. Wait for EOC.
3. Read ADC_DR.
4. Store the result.