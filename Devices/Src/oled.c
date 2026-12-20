#include "../Inc/oled.h"

uint8_t OLED_WriteCommand(I2C_Handle_t *oled, uint8_t cmd) { 
    uint8_t buffer[2] = {OLED_CTRL_CMD, cmd}; // Control byte followed by command
    return I2C_MasterSendData(oled, buffer, 2, OLED_I2C_ADDRESS_L, 0); // Send command over I2C
}

