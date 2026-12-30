#ifndef STM32F407XX_NVIC_H_
#define STM32F407XX_NVIC_H_

#include "stm32f407xx.h"

void NVIC_IRQConfig(uint8_t IRQNumber, uint8_t status) ;
void NVIC_PriorityConfig(uint8_t IRQNumber, uint8_t Priority) ; 
void NVIC_IRQHandling(uint8_t PinNumber) ;

#endif /* STM32F407XX_NVIC_H_ */