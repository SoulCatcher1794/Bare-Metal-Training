#include "adc.h"
// Clock enable macros
#define GPIOAEN         (1U << 0)  // Enable GPIOA clock in RCC_AHB1ENR
#define ADC1EN          (1U << 8)  // Enable ADC1 clock in RCC_APB2ENR
// ADC channel and sequence macros
#define ADC_CH1         (1U << 0)  // ADC sequence start in ADC_SQR3
#define ADC_SEQ_LEN     (0x00)     // ADC sequence length in ADC_SQR3
// ADC control register 2 macros
#define CR2_ADON        (1U << 0)  // ADC enable bit in ADC_CR2
#define CR2_CONT        (1U << 1)  // ADC continuous conversion mode bit in ADC_CR2
#define CR2_SWSTART     (1U << 30) // ADC software start conversion bit in ADC_CR2
// ADC status register macros
#define SR_EOC          (1U << 1)  // ADC end of conversion flag in ADC_SR

void adc_init(void){
  // Enable GPIOA and ADC1 clocks
  RCC->AHB1ENR |= GPIOAEN;
  RCC->APB2ENR |= ADC1EN;
  // Configure PA1 as analog mode
  GPIOA->MODER &= ~(3U << (1 * 2));
  GPIOA->MODER |= (3U << (1 * 2));
  // Set channel 1 as the first conversion in the sequence
  ADC1->SQR3 |= ADC_CH1;
  // Set sequence length to 1, so only one conversion is performed
  ADC1->SQR3 |= ADC_SEQ_LEN;
  // Enable ADC
  ADC1->CR2 |= CR2_ADON;
}

void adc_start_conversion(void){
  // Enable continuous conversion mode
  ADC1->CR2 |= CR2_CONT;
  // Start ADC conversion
  ADC1->CR2 |= CR2_SWSTART;
}

uint32_t adc_read(void){
  // Wait for conversion to complete
  while(!(ADC1->SR & SR_EOC));
  // Return ADC conversion result
  return ADC1->DR;
}
