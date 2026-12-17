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

void I2C_Init(I2C_Handle_t *pI2CHandle) { 

    //Configure the ACK Control (1-> Enable , 0-> Disable) 
    switch (pI2CHandle->I2CConfig.I2C_ACKControl)
    {
    case I2C_ACK_ENABLE:
        SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_ACK) ; //Set the ACK bit in CR1 to enable ACK (Bit 10)
        break;
    
    case I2C_ACK_DISABLE:
        CLR_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_ACK) ; //Clear the ACK bit in CR1 to disable ACK (Bit 10) 
        break;

    default:
        //Do Nothing
        break;
    }

    //Configure the Freq Field in CR2 Register
    uint32_t CLK = 0 ; 
    CLK = RCC_GetAPB1_CLK() ; //Get the APB1 Clock Frequency   
    uint8_t FREQ = CLK / 1000000 ;  //Convert to From MHz to Hz (1 MHz = 1,000,000 Hz) 
    WRITE_FIELD(pI2CHandle->pI2Cx->CR2 , I2C_CR2_FREQ_H ,I2C_CR2_FREQ_L , FREQ) ; //Write the FREQ value to CR2 Register (Bits 5:0) 

    //Configure the Device Address in OAR1 Register ADD (7-bit Addressing Mode) Bit(1-7) 
    uint8_t DeviceAddress = pI2CHandle->I2CConfig.I2C_DeviceAddress ; //Get the Device Address from the I2C_Config_t structure
    WRITE_FIELD(pI2CHandle->pI2Cx->OAR1 , I2C_OAR1_ADD_H , I2C_OAR1_ADD_L , DeviceAddress) ; //Write the Device Address to OAR1 Register (Bits 7:1)

}