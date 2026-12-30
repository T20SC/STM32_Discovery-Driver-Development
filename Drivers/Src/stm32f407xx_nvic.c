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

/**
 * @brief  Sets the priority of an interrupt in the NVIC.
 *
 * @param  IRQNumber    IRQ number of the interrupt.
 * @param  IRQPriority  Priority level, 0-15 (lower value = more urgent).
 *
 * @return None
 *
 * @note   Each 32-bit IPR register holds four 8-bit priority fields. The
 *         STM32F407 implements only the upper 4 bits of each field, so the
 *         value is shifted left by (8 - NO_OF_PR_BITS).
 */
void NVIC_PriorityConfig(uint8_t IRQNumber , uint8_t IRQPriority) {

    uint8_t IPRX = IRQNumber / 4 ; // Determine which IPR register to use (0-59)
    uint8_t IPRX_POS = ( (IRQNumber % 4) * 8 ) ; // Determine the position within the IPR register (0-3)
    uint8_t Shift = IPRX_POS + (8 -NO_OF_PR_BITS) ; //The First 4-bits are reserved , shift by (8-NO_PR) = 4  

    uint32_t tmp = *(NVIC_IPR_BASE_ADDR + IPRX);   

    tmp &= ~(0xFFU << IPRX_POS);   // Clear the 8 bits for the interrupt priority
    tmp |= ((uint32_t)IRQPriority << (Shift) );    // Set the priority for the interrupt
    *(NVIC_IPR_BASE_ADDR + IPRX) = tmp;
}

