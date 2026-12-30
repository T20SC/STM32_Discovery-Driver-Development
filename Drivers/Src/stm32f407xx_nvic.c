#include "../Inc/stm32f407xx_nvic.h" 

/**
 * @brief  Enables or disables an interrupt in the NVIC.
 *
 * @param  IRQNumber  IRQ number of the interrupt (0-95 handled here).
 * @param  status     ENABLE or DISABLE.
 *
 * @return None
 *
 * @note   This does not set the priority (see NVIC_PriorityConfig), and the
 *         peripheral's own interrupt enable bits must be set separately.
 */
void NVIC_IRQConfig(uint8_t IRQNumber, uint8_t status) { 
      if(status == ENABLE) {
        //Enable the interrupt in the NVIC (Nested Vectored Interrupt Controller)
        if(IRQNumber <= 31) {
            // Set the corresponding bit in NVIC_ISER0 to enable the interrupt
            *NVIC_ISER0 |= (1U << IRQNumber) ;
        }
        else if(IRQNumber > 31 && IRQNumber < 64) {
            // Set the corresponding bit in NVIC_ISER1 to enable the interrupt
            *NVIC_ISER1 |= (1U << (IRQNumber % 32)) ;
        }
        else if(IRQNumber >= 64 && IRQNumber < 96) {
            // Set the corresponding bit in NVIC_ISER2 to enable the interrupt
            *NVIC_ISER2 |= (1U << (IRQNumber % 64)) ;
        }
    }
    else if(status == DISABLE) {
        //Disable the interrupt in the NVIC (Nested Vectored Interrupt Controller)
        if(IRQNumber <= 31) {
            // Set the corresponding bit in NVIC_ICER0 to disable the interrupt
            *NVIC_ICER0 = (1U << IRQNumber) ;
        }
        else if(IRQNumber > 31 && IRQNumber < 64) {
            // Set the corresponding bit in NVIC_ICER1 to disable the interrupt
            *NVIC_ICER1 = (1U << (IRQNumber % 32)) ;
        }
        else if(IRQNumber >= 64 && IRQNumber < 96) {
            // Set the corresponding bit in NVIC_ICER2 to disable the interrupt
            *NVIC_ICER2 = (1U << (IRQNumber % 64)) ;
        }
    }
}