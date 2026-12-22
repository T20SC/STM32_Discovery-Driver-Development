#include "../Inc/oled.h"

/*=======================================================================
 * @fn          - OLED_WriteCommand
 * @brief       - Send command to oled.
 * @param[in]   - oled: Pointer to the I2C handle used for OLED communication. 
 * @param[in]   - cmd: the command we want to send
 * @return      - Returns the status of the I2C command transmission.
 *=====================================================================*/
uint8_t OLED_WriteCommand(I2C_Handle_t *oled, uint8_t cmd) { 
    uint8_t buffer[2] = {OLED_CTRL_CMD, cmd}; // Control byte followed by command
    return I2C_MasterSendData(oled, buffer, 2, OLED_I2C_ADDRESS_L, 0); // Send command over I2C
} 

/*=======================================================================
 * @fn          - OLED_Display_OFF
 * @brief       - Turns the OLED display off.
 * @param[in]   - oled: Pointer to the I2C handle used for OLED communication.
 * @return      - Returns the status of the I2C command transmission.
 * @note        - Sends the DISPLAY_OFF command (0xAE) to the SSD1306.
 *=====================================================================*/
uint8_t OLED_Display_OFF(I2C_Handle_t *oled) { 
    return OLED_WriteCommand(oled , DISPLAY_OFF) ;
}

/*=======================================================================
 * @fn          - OLED_Display_ON
 * @brief       - Turns the OLED display on.
 * @param[in]   - oled: Pointer to the I2C handle used for OLED communication.
 * @return      - Returns the status of the I2C command transmission.
 * @note        - Sends the DISPLAY_ON command (0xAF) to the SSD1306.
 *=====================================================================*/
uint8_t OLED_Display_ON(I2C_Handle_t *oled) { 
    return OLED_WriteCommand(oled , DISPLAY_ON) ;
} 

/*=======================================================================
 * @fn          - OLED_WriteData
 * @brief       - Transmits a single display data byte to the SSD1306.
 * @param[in]   - oled: Pointer to the I2C handle used for OLED communication.
 * @param[in]   - data: Data byte to be written into the SSD1306 GDDRAM.
 * @return      - Returns the status of the I2C transmission.
 * @note        - Prepends the OLED data control byte (0x40) before
 *                transmitting the actual data byte.
 *=====================================================================*/
uint8_t OLED_WriteData(I2C_Handle_t *oled, uint8_t data) { 
    uint8_t buffer[2] = {OLED_CTRL_DATA , data} ; 
    return I2C_MasterSendData(oled, buffer, 2, OLED_I2C_ADDRESS_L, 0); // Send data over I2C
}