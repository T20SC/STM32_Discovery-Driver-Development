#ifndef STM32F407XX_NVIC_H_
#define STM32F407XX_NVIC_H_

#include "stm32f407xx.h"

void NVIC_IRQConfig(uint8_t IRQNumber, uint8_t status) ;        // enable/disable the NVIC interrup
void NVIC_PriorityConfig(uint8_t IRQNumber, uint8_t Priority) ; // set the NVIC interrupt priority

#endif /* STM32F407XX_NVIC_H_ */