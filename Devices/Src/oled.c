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
 *               - Send One Byte of Data
 *=====================================================================*/
uint8_t OLED_WriteData(I2C_Handle_t *oled, uint8_t data) { 
    uint8_t buffer[2] = {OLED_CTRL_DATA , data} ; 
    return I2C_MasterSendData(oled, buffer, 2, OLED_I2C_ADDRESS_L, 0); // Send data over I2C
}

/*=======================================================================
 * @fn          - OLED_Init
 * @brief       - Initializes the SSD1306 OLED (128x64) and turns it on.
 * @param[in]   - oled: Pointer to the I2C handle used for OLED communication.
 * @return      - I2C_ACK if all commands were sent, I2C_NACK if the
 *                display did not acknowledge.
 * @note        - Sends the whole init sequence in one I2C transaction,
 *                starting with a single command control byte (0x00).
 *              - GPIO pins and the I2C peripheral must be set up first.
 *              - Wait about 100 ms after power-up before calling.
 *              - Does not clear display RAM, so random noise may show
 *                until the screen is cleared.
 *=====================================================================*/
uint8_t OLED_Init(I2C_Handle_t *oled) { 
    uint8_t cmd_buf[] = { 
    OLED_CTRL_CMD,                              /* 0x00: all that follows is commands */
    DISPLAY_OFF,
    SET_CLOCK_DIV,      CLOCK_DIV_DEFAULT,
    SET_MUX_RATIO,      MUX_RATIO_64,
    SET_DISPLAY_OFFSET, DISPLAY_OFFSET_NONE,
    SET_START_LINE,
    SET_CHARGE_PUMP,    CHARGE_PUMP_ENABLE,
    SET_ADDR_MODE,      ADDR_MODE_HORIZONTAL,
    SET_SEG_REMAP,
    SET_COM_SCAN_DEC,
    SET_COM_PINS,       COM_PINS_128X64,
    SET_CONTRAST,       CONTRAST_DEFAULT,
    SET_PRECHARGE,      PRECHARGE_INTERNAL_VCC,
    SET_VCOMH,          VCOMH_DEFAULT,
    DISPLAY_FROM_RAM,
    DISPLAY_NORMAL,
    DISPLAY_ON
    } ; 

    return I2C_MasterSendData(oled ,cmd_buf , sizeof(cmd_buf) , OLED_I2C_ADDRESS_L , 0) ;
}