#include "../Inc/stm32f407xx_i2c.h"    

static void I2C_HandleSB(I2C_Handle_t *pI2CHandle);
static void I2C_HandleADDR(I2C_Handle_t *pI2CHandle);
static void I2C_HandleBTF(I2C_Handle_t *pI2CHandle);
static void I2C_HandleSTOPF(I2C_Handle_t *pI2CHandle);
static void I2C_HandleTXE(I2C_Handle_t *pI2CHandle);
static void I2C_HandleRXNE(I2C_Handle_t *pI2CHandle); 
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);

/*=======================================================================
 * @fn          - I2C_GetFlagStatus
 * @brief       - This function reads the status of a specific flag from the I2C peripheral's status registers (SR1 or SR2).
 * @param[in]   - pI2Cx: Pointer to the I2C peripheral (I2C1, I2C2, or I2C3).
 * @param[in]   - FlagName: The specific flag to check (e.g., I2C_SR1_SB, I2C_SR1_ADDR, etc.).
 * @param[in]   - SRx: Specifies which status register to read from (I2C_SR1 or I2C_SR2).
 * @return      - Returns 1 if the flag is set, 0 if the flag is not set, and RESET for invalid SRx values.
 * @note        - This function uses bitwise operations to check the status of the specified flag in the appropriate status register.
 *=====================================================================*/
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName , uint8_t SRx) { 
    if(SRx == I2C_SR1) { 
        return GET_BIT(pI2Cx->SR1 , FlagName) ; 
    } 
    else if(SRx == I2C_SR2) { 
        return GET_BIT(pI2Cx->SR2 , FlagName) ; 
    } 
    else { 
        return RESET ; //Invalid SRx value
    }
}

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

/*=======================================================================
 * @fn          - I2C_Init
 * @brief       - This function initializes the I2C peripheral with the specified configuration.
 * @param[in]   - pI2CHandle: Pointer to the I2C handle containing the peripheral base address and configuration.
 * @return      - None
 * @note        - This function configures the CR1, CR2, OAR1,CCR and TRISE registers of the specified I2C peripheral based on the provided configuration.
 * @note        - Clock Must be enabled before calling this function.
 *=====================================================================*/
void I2C_Init(I2C_Handle_t *pI2CHandle) { 

    I2C_PeripheralControl(pI2CHandle->pI2Cx , DISABLE) ; //Disable the I2C Peripheral (Clear PE Bit in CR1 Register) to Configure the I2C Peripheral (RM: Page 859)

    //Configure the Freq Field in CR2 Register
    uint32_t CLK = 0 ; 
    CLK = RCC_GetAPB1_CLK() ; //Get the APB1 Clock Frequency   
    uint8_t FREQ = CLK / 1000000 ;  //Convert to From Hz to MHz (1 MHz = 1,000,000 Hz) 
    WRITE_FIELD(pI2CHandle->pI2Cx->CR2 , I2C_CR2_FREQ_H ,I2C_CR2_FREQ_L , FREQ) ; //Write the FREQ value to CR2 Register (Bits 5:0) 

    //Configure the Device Address in OAR1 Register ADD (7-bit Addressing Mode) Bit(1-7) 
    uint8_t DeviceAddress = pI2CHandle->I2CConfig.I2C_DeviceAddress ; //Get the Device Address from the I2C_Config_t structure
    WRITE_FIELD(pI2CHandle->pI2Cx->OAR1 , I2C_OAR1_ADD_H , I2C_OAR1_ADD_L , DeviceAddress) ; //Write the Device Address to OAR1 Register (Bits 7:1)
    
    /*================================================*/
    SET_BIT(pI2CHandle->pI2Cx->OAR1 , I2C_OAR1_BIT14) ;  //Refrence Manual: Bit 14 of OAR1 must be kept at 1 by software (RM: Page 859)
    /*================================================*/ 

    //CCR Register Configuration (Clock Control Register) and Calculation  
    uint32_t CCRValue = 0 ;
    if(pI2CHandle->I2CConfig.I2C_SCLSpeed <= I2C_SCL_SPEED_S_100K) {  
        CLR_BIT(pI2CHandle->pI2Cx->CCR , I2C_CCR_FS) ; //Clear the FS bit in CCR Register to enable Standard Mode (Bit 15)
        //Standard Mode (100KHz) 
        //T_Low = T_high = CCR * T_PCLK1 (T_PCLK1 = 1 / F_PCLK1) 
        // CCR = F_PCLK1 / (2 * I2C_SCLSpeed) 
        CCRValue = DIV_CEIL(CLK, (2U * pI2CHandle->I2CConfig.I2C_SCLSpeed))  ; //Calculating CCR And Masking to 12 bits (CCR is 12 bits wide)
        WRITE_FIELD(pI2CHandle->pI2Cx->CCR , I2C_CCR_CCR_H , I2C_CCR_CCR_L , CCRValue) ; //Write the CCR value to CCR Register (Bits 11:0)

    } 
    else if(pI2CHandle->I2CConfig.I2C_SCLSpeed <= I2C_SCL_SPEED_F_400K) {  
        SET_BIT(pI2CHandle->pI2Cx->CCR , I2C_CCR_FS) ; //Set the FS bit in CCR Register to enable Fast Mode (Bit 15)

        //Fast Mode (400KHz) 
        // CCR = F_PCLK1 / (3 * I2C_SCLSpeed) for DutyCycle = 2 
        // CCR = F_PCLK1 / (25 * I2C_SCLSpeed) for DutyCycle = 16/9 
        if(pI2CHandle->I2CConfig.I2C_FMDutyCycle == I2C_FM_DUTY_2) { 
            CCRValue = DIV_CEIL(CLK, 3U * pI2CHandle->I2CConfig.I2C_SCLSpeed) ; 
            CLR_BIT(pI2CHandle->pI2Cx->CCR , I2C_CCR_DUTY) ; //Clear the DUTY bit in CCR Register to set Duty Cycle to 2 (Bit 14)
        } 
        else if(pI2CHandle->I2CConfig.I2C_FMDutyCycle == I2C_FM_DUTY_16_9) { 
            CCRValue = DIV_CEIL(CLK, 25U * pI2CHandle->I2CConfig.I2C_SCLSpeed)  ; 
            SET_BIT(pI2CHandle->pI2Cx->CCR , I2C_CCR_DUTY) ; //Set the DUTY bit in CCR Register to set Duty Cycle to 16/9 (Bit 14)

        }
    WRITE_FIELD(pI2CHandle->pI2Cx->CCR , I2C_CCR_CCR_H , I2C_CCR_CCR_L , CCRValue) ; //Write the CCR value to CCR Register (Bits 11:0)
}

    
    //Configure the TRISE Register (Maximum Rise Time)
    if(pI2CHandle->I2CConfig.I2C_SCLSpeed <= I2C_SCL_SPEED_S_100K) { 
        //Standard Mode (100KHz) 
        //TRISE = (Maximum Rise Time / T_PCLK1) + 1 
        //Maximum Rise Time = 1000ns (RM: Page 866)
        uint32_t TRISEValue = (CLK / 1000000U) + 1 ; //Calculating TRISE / Trise = 1 MicroSecond
        WRITE_FIELD(pI2CHandle->pI2Cx->TRISE , I2C_TRISE_TRISE_H , I2C_TRISE_TRISE_L , TRISEValue) ; //Write the TRISE value to TRISE Register (Bits 5:0)
    } 
    else if(pI2CHandle->I2CConfig.I2C_SCLSpeed <= I2C_SCL_SPEED_F_400K) { 
        //Fast Mode (400KHz) 
        //TRISE = (Maximum Rise Time / T_PCLK1) + 1 
        //Maximum Rise Time = 300ns (RM: Page 866)
        uint32_t TRISEValue = ((CLK / 1000000U) * 3U) / 10U  + 1U; //Calculating TRISE / Trise = 0.3 MicroSecond
        WRITE_FIELD(pI2CHandle->pI2Cx->TRISE , I2C_TRISE_TRISE_H , I2C_TRISE_TRISE_L , TRISEValue) ; //Write the TRISE value to TRISE Register (Bits 5:0)
    }
    else { 
        //Invalid SCL Speed
        //Do Nothing
    }
 
    I2C_PeripheralControl(pI2CHandle->pI2Cx , ENABLE) ; //Enable the I2C Peripheral to set ACK bit in CR1 Register (RM: Page 859)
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
} 

/*=======================================================================
 * @fn          - I2C_DeInit
 * @brief       - This function de-initializes the I2C peripheral by resetting its registers to default values.
 * @param[in]   - pI2Cx: Pointer to the I2C peripheral (I2C1, I2C2, or I2C3).
 * @return      - None
 * @note        - This function asserts and releases the reset bit in the RCC APB1RSTR register for the specified I2C peripheral.
 *=====================================================================*/
void I2C_DeInit(I2C_RegDef_t *pI2Cx) { 
    if(pI2Cx == I2C1) {
        SET_BIT(RCC->APB1RSTR , RCC_I2C1EN) ; // assert reset
        CLR_BIT(RCC->APB1RSTR , RCC_I2C1EN) ; // release reset
    } 
    else if(pI2Cx == I2C2) {
        SET_BIT(RCC->APB1RSTR , RCC_I2C2EN) ; // assert reset
        CLR_BIT(RCC->APB1RSTR , RCC_I2C2EN) ; // release reset
    } 
    else if(pI2Cx == I2C3) {
        SET_BIT(RCC->APB1RSTR , RCC_I2C3EN) ; // assert reset
        CLR_BIT(RCC->APB1RSTR , RCC_I2C3EN) ; // release reset
    }
}

/*=======================================================================
 * @fn          - I2C_MasterSendData
 * @brief       - This function sends data from the master to a slave device over the I2C bus.
 * @param[in]   - pI2CHandle: Pointer to the I2C handle containing the peripheral base address and configuration.
 * @param[in]   - pTxBuffer: Pointer to the data buffer containing the data to be sent.
 * @param[in]   - Len: Length of the data to be sent (in bytes).
 * @param[in]   - SlaveAddr: 7-bit address, unshifted (the function shifts it and clears R/nW)
 * @param[in]   - Sr: 0: send STOP at the end, nonzero: keep the bus for a repeated start.
 * @return      - uint8_t : ACK (0) on success, NACK (1) if the slave did not acknowledge.
 * @note        - This function generates a start condition, sends the slave address, and transmits the data bytes in a blocking manner.
 *=====================================================================*/
uint8_t I2C_MasterSendData(I2C_Handle_t *pI2CHandle , uint8_t *pTxBuffer , uint32_t Len , uint8_t SlaveAddr , uint8_t Sr) {  

    while (GET_BIT(pI2CHandle->pI2Cx->CR1, I2C_CR1_STOP)) { 
        // previous STOP still in progress
    }   

    //1. Generate Start Condition
    SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_START) ; //Set the START bit in CR1 to generate Start Condition (Bit) 

    //2. Confirm that Start Generation is completed by checking the SB flag in the SR1 register (SB = 1)
    while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_SB , I2C_SR1)) { 
        //Wait until SB flag is set in SR1 register (SB = 1)
        //Reading the SR1 register clears the SB flag (RM: Page 863) 
    } 

    //3. Send the Address of the Slave with R/nW bit 
    SlaveAddr = SlaveAddr << 1 ; //Left Shift the Slave Address by 1 to make space for R/nW bit (Bit 0)
    SlaveAddr &= ~(1U) ; //Clear the R/nW bit (Bit 0) to indicate Write operation (0 = Write, 1 = Read)
    pI2CHandle->pI2Cx->DR = SlaveAddr ; //Write the Slave Address to the Data Register (DR) to send it on the bus

    //4. Confirm that Address Phase is completed by checking the ADDR flag in the SR1 register (ADDR = 1)
    while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_ADDR , I2C_SR1)) { 
        //Wait until ADDR flag is set in SR1 register (ADDR = 1)
        //Reading the SR1 register followed by reading the SR2 register clears the ADDR flag (RM: Page 863)  
        if(I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_AF , I2C_SR1)) { 
            //If NACK is received from the slave (AF = 1), generate STOP condition and return 
            CLR_BIT(pI2CHandle->pI2Cx->SR1, I2C_SR1_AF);   // clear the sticky flag
            SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_STOP) ; //Set the STOP bit in CR1 to generate Stop Condition (Bit 9)
            return I2C_NACK; //Return from the function as the slave did not acknowledge the address
        }
    } 
    //5. Clear the ADDR flag by reading by reading SR2 (RM: Page 863) / SR1 Was Read by step 4
    uint32_t dummy_read = pI2CHandle->pI2Cx->SR2 ; //Read SR2 register (to clear ADDR flag) 
    (void)dummy_read ; //Suppress unused variable warning

    //6. Send the Data until Len becomes 0 
    while (Len > 0) { 
        while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_TXE , I2C_SR1)) { 
            //Wait until TXE flag is set in SR1 register (TXE = 1)
            //TXE = 1 indicates that the Data Register (DR) is empty and ready for new data

            //Check for NACK from the slave (AF = 1)
            if (I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_SR1_AF, I2C_SR1)) {
                CLR_BIT(pI2CHandle->pI2Cx->SR1, I2C_SR1_AF);
                SET_BIT(pI2CHandle->pI2Cx->CR1, I2C_CR1_STOP);
                return I2C_NACK;
            }
        } 
        pI2CHandle->pI2Cx->DR = *pTxBuffer ; //Write the Data to the Data Register (DR) to send it on the bus
        pTxBuffer++ ; //Increment the buffer pointer to point to the next byte of data
        Len-- ; //Decrement the length of data to be sent
    }

    //7. When Len becomes 0, wait for TXE = 1 and BTF = 1 before generating the STOP condition 
    //When BTF = 1 SCL will be stretched low (SCL = 0) until the STOP condition is generated
    while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_TXE , I2C_SR1) || !I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_BTF , I2C_SR1)) { 
        //Wait until TXE and BTF flags are set in SR1 register (TXE = 1 and BTF = 1)  

        //Check for NACK from the slave (AF = 1)
        if (I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_SR1_AF, I2C_SR1)) {
            CLR_BIT(pI2CHandle->pI2Cx->SR1, I2C_SR1_AF);
            SET_BIT(pI2CHandle->pI2Cx->CR1, I2C_CR1_STOP);
            return I2C_NACK;
        }
    } 

    //8. STOP unless the caller wants a repeated start
    if (Sr == 0) {
        SET_BIT(pI2CHandle->pI2Cx->CR1, I2C_CR1_STOP);
    }
    
    return I2C_ACK ; //Return from the function as the data has been sent successfully
} 


/*=======================================================================
 * @fn          - I2C_MasterReceiveData
 * @brief       - Reads data from a slave as master (blocking).
 * @param[in]   - pI2CHandle: Pointer to the I2C handle.
 * @param[out]  - pRxBuffer: Where the received bytes are stored.
 * @param[in]   - Len: Number of bytes to read (at least 1).
 * @param[in]   - SlaveAddr: 7-bit slave address, not shifted.
 * @param[in]   - Sr: 0 sends STOP at the end, 1 keeps the bus for a
 *                repeated start.
 * @return      - I2C_ACK on success, I2C_NACK if the slave did not
 *                acknowledge its address.
 * @note        - ACKs every byte except the last one, which is NACKed.
 *              - Leaves ACK enabled on return after a successful read.
 *              - Has no timeout, so a stuck bus will hang it.
 *              - 2-byte reads do not use the POS method yet.
 *=====================================================================*/
uint8_t I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle , uint8_t *pRxBuffer , uint32_t Len , uint8_t SlaveAddr , uint8_t Sr) {  

    if (Len == 0) {
        return I2C_ACK;
    }

    while(GET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_STOP)) { 
        //Loop Until Stop bit is cleared
    } 

    SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_START) ;  
    
    while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_SB , I2C_SR1)) { 
        //Wait until SB flag is set in SR1 register (SB = 1)
        //Reading the SR1 register clears the SB flag (RM: Page 863) 
    } 

    SlaveAddr = SlaveAddr << 1 ; //Left Shift the Slave Address by 1 to make space for R/nW bit (Bit 0)
    SlaveAddr |= (1U) ; //Set the R/nW bit (Bit 0) to indicate Read operation (0 = Write, 1 = Read)  
    pI2CHandle->pI2Cx->DR = SlaveAddr ; //Write the Slave Address to the Data Register (DR) to send it on the bus 


    while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_ADDR , I2C_SR1)) { 
        //Wait until ADDR flag is set in SR1 register (ADDR = 1)
        //Reading the SR1 register followed by reading the SR2 register clears the ADDR flag (RM: Page 863)  

        if(I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_AF , I2C_SR1)) { 
            //If NACK is received (AF = 1), generate STOP condition and return 
            CLR_BIT(pI2CHandle->pI2Cx->SR1, I2C_SR1_AF);   // clear the sticky flag
            SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_STOP) ; //Set the STOP bit in CR1 to generate Stop Condition (Bit 9)
            return I2C_NACK; //Return from the function as the slave did not acknowledge the address
        } 
    }  

    if(Len == 1) { 
        //Short 1 Byte Recieve 
        CLR_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_ACK) ; 
        uint32_t dummy_read = pI2CHandle->pI2Cx->SR2 ; //Read SR2 Register
        (void)dummy_read ; //Suppress unused variable warning 

        if(Sr == 0) { 
            SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_STOP) ;
        }

        while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_RXNE , I2C_SR1)) { 
            //wait until RXNE is Set
        }
        *pRxBuffer = pI2CHandle->pI2Cx->DR ;
        SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_ACK) ;
        return I2C_ACK ;
    }

    else { 
        SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_ACK) ; 
        uint32_t dummy_read = pI2CHandle->pI2Cx->SR2 ; //Read SR2 Register
        (void)dummy_read ; //Suppress unused variable warning 
        while(Len != 0) { 
            if(Len == 1) { 
                CLR_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_ACK) ;   
                if(Sr == 0) { 
                    SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_STOP) ;
                } 
                while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_RXNE , I2C_SR1)) { 
                    //Wait until RXNE is Set
                }
                *pRxBuffer = pI2CHandle->pI2Cx->DR ;
                SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_ACK) ;
                return I2C_ACK ;
            } 
            else { 
                while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx , I2C_SR1_RXNE , I2C_SR1)) { 
                    //Wait until RXNE is Set
                }
                *pRxBuffer = pI2CHandle->pI2Cx->DR ; 
                pRxBuffer++ ; 
                --Len ;
            } 
        }
    }
    
    
SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_ACK) ;
  
return I2C_ACK ; 
} 

/**
 * @brief  Starts an interrupt-based master transmission.
 *
 * @param  pI2CHandle  Pointer to the I2C handle.
 * @param  pTxBuffer   Data to send. Must stay valid until the transfer ends.
 * @param  Len         Number of bytes to send.
 * @param  SlaveAddr   7-bit slave address, not shifted.
 * @param  Sr          Repeated start setting (I2C_SR_ENABLE or I2C_SR_DISABLE).
 *
 * @return State on entry: I2C_READY if the request was accepted, otherwise
 *         I2C_BUSY_TX or I2C_BUSY_RX.
 *
 * @note   Saves the transfer details, generates START and enables the event,
 *         buffer and error interrupts. The address and data are sent by the
 *         ISR.
 */
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle , uint8_t *pTxBuffer , uint32_t Len , uint8_t SlaveAddr , uint8_t Sr) { 
    uint8_t state = pI2CHandle->TxRxState ;  

    if((state != I2C_BUSY_RX) && (state != I2C_BUSY_TX)) { 
        pI2CHandle->pTxBuffer = pTxBuffer ;
		pI2CHandle->TxLen = Len ;
		pI2CHandle->TxRxState = I2C_BUSY_TX ;
		pI2CHandle->DevAddr = SlaveAddr ;
		pI2CHandle->Sr = Sr ; 

        //Generate START Condition 
        SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_START) ; 

		//enable ITBUFEN Control Bit
		SET_BIT(pI2CHandle->pI2Cx->CR2 , I2C_CR2_ITBUFEN) ;  

        //enable ITEVFEN Control Bit
		SET_BIT(pI2CHandle->pI2Cx->CR2 , I2C_CR2_ITEVTEN) ;

		//enable ITERREN Control Bit
        SET_BIT(pI2CHandle->pI2Cx->CR2 , I2C_CR2_ITERREN) ;
    } 
    return state ;
} 

/**
 * @brief  Starts an interrupt-based master reception.
 *
 * @param  pI2CHandle  Pointer to the I2C handle.
 * @param  pRxBuffer   Where received data is stored. Must stay valid until the
 *                     transfer ends.
 * @param  Len         Number of bytes to receive.
 * @param  SlaveAddr   7-bit slave address, not shifted.
 * @param  Sr          Repeated start setting (I2C_SR_ENABLE or I2C_SR_DISABLE).
 *
 * @return State on entry: I2C_READY if the request was accepted, otherwise
 *         I2C_BUSY_TX or I2C_BUSY_RX.
 *
 * @note   Saves the transfer details, generates START and enables the event,
 *         buffer and error interrupts. The address is sent and the data is
 *         received by the ISR.
 */
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle , uint8_t *pRxBuffer , uint32_t Len , uint8_t SlaveAddr , uint8_t Sr) { 
    uint8_t state = pI2CHandle->TxRxState;

	if( (state != I2C_BUSY_TX) && (state != I2C_BUSY_RX))
	{
		pI2CHandle->pRxBuffer = pRxBuffer ;
		pI2CHandle->RxLen = Len ;
		pI2CHandle->TxRxState = I2C_BUSY_RX ;
		pI2CHandle->RxSize = Len ; //Rxsize is used in the ISR code to manage the data reception 
		pI2CHandle->DevAddr = SlaveAddr ;
		pI2CHandle->Sr = Sr ;

		//Generate START Condition
		SET_BIT(pI2CHandle->pI2Cx->CR1 , I2C_CR1_START) ;

		//enable ITBUFEN Control Bit
		SET_BIT(pI2CHandle->pI2Cx->CR2 , I2C_CR2_ITBUFEN) ;  

        //enable ITEVFEN Control Bit
		SET_BIT(pI2CHandle->pI2Cx->CR2 , I2C_CR2_ITEVTEN) ;

		//enable ITERREN Control Bit
        SET_BIT(pI2CHandle->pI2Cx->CR2 , I2C_CR2_ITERREN) ;
		
	}

	return state;
}


/**
 * @brief  Enables or disables an I2C interrupt in the NVIC.
 *
 * @param  IRQNumber  I2C event or error IRQ number (e.g. I2C1_IRQ_EV).
 * @param  status     ENABLE or DISABLE.
 *
 * @return None
 *
 * @note   Wrapper around NVIC_IRQConfig. It does not set the I2C interrupt
 *         enable bits in CR2.
 */
void I2C_IRQInterrupt_Config(uint8_t IRQNumber , uint8_t status) { 
    NVIC_IRQConfig(IRQNumber , status) ;
} 

/**
 * @brief  Sets the NVIC priority of an I2C interrupt.
 *
 * @param  IRQNumber    I2C event or error IRQ number (e.g. I2C1_IRQ_EV).
 * @param  IRQPriority  Priority level, 0-15 (lower value = more urgent).
 *
 * @return None
 *
 * @note   Wrapper around NVIC_PriorityConfig. It does not enable the
 *         interrupt (see I2C_IRQInterrupt_Config).
 */
void I2C_IRQPriority_Config(uint8_t IRQNumber , uint8_t IRQPriority) { 
    NVIC_PriorityConfig(IRQNumber , IRQPriority) ;
}


void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle) { 
    uint8_t ITEVTEN = GET_BIT(pI2CHandle->pI2Cx->CR2 , I2C_CR2_ITEVTEN) ; 
    uint8_t ITBUFEN = GET_BIT(pI2CHandle->pI2Cx->CR2 , I2C_CR2_ITBUFEN) ;

    if(ITEVTEN) { 
        //Handle for interrupt Generated by SB 
        if(GET_BIT(pI2CHandle->pI2Cx->SR1 , I2C_SR1_SB)) { 
            I2C_HandleSB(pI2CHandle) ;
        } 
        
        //Handle for interrupt Generated by ADDR
        if(GET_BIT(pI2CHandle->pI2Cx->SR1 , I2C_SR1_ADDR)) { 
            I2C_HandleADDR(pI2CHandle) ;
        }

        //Handle for interrupt Generated by BTF
        if(GET_BIT(pI2CHandle->pI2Cx->SR1 , I2C_SR1_BTF)) { 

        }

        //Handle fo rinterrupt Generated by stop flag 
        if(GET_BIT(pI2CHandle->pI2Cx->SR1 , I2C_SR1_STOPF)) { 

        }

        if(ITBUFEN) { 
            if(GET_BIT(pI2CHandle->pI2Cx->SR1 , I2C_SR1_RXNE)) { 

            } 
            if(GET_BIT(pI2CHandle->pI2Cx->SR1 , I2C_SR1_TXE)) { 

            }
        }
    }

}

/**
 * @brief  Sends the slave address with the R/W bit cleared (write).
 *
 * @param  pI2Cx      Base address of the I2C peripheral.
 * @param  SlaveAddr  7-bit slave address, not shifted.
 *
 * @return None
 *
 * @note   Call only after SB is set and SR1 has been read.
 */
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
    pI2Cx->DR = (uint8_t)(SlaveAddr << 1);          // R/W = 0 (write)
} 

/**
 * @brief  Sends the slave address with the R/W bit set (read).
 *
 * @param  pI2Cx      Base address of the I2C peripheral.
 * @param  SlaveAddr  7-bit slave address, not shifted.
 *
 * @return None
 *
 * @note   Call only after SB is set and SR1 has been read.
 */
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
    pI2Cx->DR = (uint8_t)((SlaveAddr << 1) | 1U);
}

/**
 * @brief  Handles the SB event by starting the address phase.
 *
 * @param  pI2CHandle  Pointer to the I2C handle.
 *
 * @return None
 *
 * @note   SB is set after START is generated. It is cleared by reading SR1
 *         and then writing the address to DR. TxRxState selects whether the
 *         address is sent for a write or a read.
 */
static void I2C_HandleSB(I2C_Handle_t *pI2CHandle)
{
    if (pI2CHandle->TxRxState == I2C_BUSY_TX) { 
        I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
    }  
    else if (pI2CHandle->TxRxState == I2C_BUSY_RX) { 
        I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, pI2CHandle->DevAddr); 
    }
}

/**
 * @brief  Handles the ADDR event in master mode.
 *
 * @param  pI2CHandle  Pointer to the I2C handle.
 *
 * @return None
 *
 * @note   ADDR is cleared by reading SR1 then SR2, which releases SCL. For a
 *         1-byte reception, ACK is disabled first so the byte is NACKed.
 *         STOP is not generated here.
 */
static void I2C_HandleADDR(I2C_Handle_t *pI2CHandle) {  
    if (pI2CHandle->TxRxState == I2C_BUSY_RX && pI2CHandle->RxSize == 1) { 
    CLR_BIT(pI2CHandle->pI2Cx->CR1, I2C_CR1_ACK);
    }
    (void)pI2CHandle->pI2Cx->SR1;   //Reading SR1 without needing a variable
    (void)pI2CHandle->pI2Cx->SR2;   //Reading SR2 without needing a variable  
}