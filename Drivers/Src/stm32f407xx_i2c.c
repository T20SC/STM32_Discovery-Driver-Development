#include "../Inc/stm32f407xx_i2c.h" 

/*=======================================================================
 * @fn          - I2C_CLK_Control
 * @brief       - This function enables or disables the peripheral clock for the given I2C peripheral.
 * @param[in]   - pI2Cx: Pointer to the I2C peripheral (I2C1, I2C2, or I2C3).
 * @param[in]   - status: HIGH to enable the clock, LOW to disable the clock.
 * @return      - None
 * @note        - This function modifies the RCC APB1ENR register to control the clock for the specified I2C peripheral.
 *=======================================================================*/
void I2C_CLK_Control(I2C_RegDef_t *pI2Cx , uint8_t status) { 
    switch(status) {
        case HIGH : 
            if(pI2Cx == I2C1) {
                SET_BIT(RCC->APB1ENR , RCC_I2C1EN) ; 
            } 
            else if(pI2Cx == I2C2) {
                SET_BIT(RCC->APB1ENR , RCC_I2C2EN) ; 
            }
             else if(pI2Cx == I2C3) {
                SET_BIT(RCC->APB1ENR , RCC_I2C3EN) ; 
            }
            break ;

        case LOW : 
            if(pI2Cx == I2C1) {
                CLR_BIT(RCC->APB1ENR , RCC_I2C1EN) ; 
            }
             else if(pI2Cx == I2C2) {
                CLR_BIT(RCC->APB1ENR , RCC_I2C2EN) ; 
            } 
            else if(pI2Cx == I2C3) {
                CLR_BIT(RCC->APB1ENR , RCC_I2C3EN) ; 
            }
            break ; 
    }
}

/*=======================================================================
 * @fn          - I2C_PeripheralControl
 * @brief       - This function enables or disables the I2C peripheral by setting or clearing the PE bit in the CR1 register.
 * @param[in]   - pI2Cx: Pointer to the I2C peripheral (I2C1, I2C2, or I2C3).
 * @param[in]   - status: HIGH to enable the peripheral, LOW to disable the peripheral.
 * @return      - None
 * @note        - This function modifies the CR1 register of the specified I2C peripheral to control its operation.
 *=====================================================================*/
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx , uint8_t status) { 
    switch(status) {
        case HIGH : 
            SET_BIT(pI2Cx->CR1 , I2C_CR1_PE) ; 
            break ; 

        case LOW : 
            CLR_BIT(pI2Cx->CR1 , I2C_CR1_PE) ; 
            break ; 
    }
}