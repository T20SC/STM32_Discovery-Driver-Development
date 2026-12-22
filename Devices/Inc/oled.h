#ifndef OLED_H_
#define OLED_H_ 

#include "../../Drivers/Inc/stm32f407xx_i2c.h" 
#include "../../Drivers/Inc/stm32f407xx_gpio.h" 
#include "../../Drivers/Inc/stm32f407xx_systick.h" 
#include "../../Utils/Inc/bitmath.h" 

#define OLED_I2C_ADDRESS_L  0x3C   // 7-bit address, SA0 low 
#define OLED_I2C_ADDRESS_H  0x3D   // 7-bit address, SA0 high 


// Control byte = [Co][D/C#][000000]
// Co = 0: the D/C# choice applies to all remaining bytes in the transfer
#define OLED_CTRL_CMD       0x00   // Co=0, D/C#=0: following bytes are commands
#define OLED_CTRL_DATA      0x40   // Co=0, D/C#=1: following bytes are display data 

//  Control byte = [Co][D/C#][000000] 
//  Co = 1: the D/C# choice applies only to the next byte in the transfer 
#define OLED_CTRL_CMD_SINGLE  0x80   // Co=1, D/C#=0: next byte is a command
#define OLED_CTRL_DATA_SINGLE 0xC0   // Co=1, D/C#=1: next byte is display data 

//Commands 
#define DISPLAY_OFF     0xAE    //Display Command : 0ff
#define DISPLAY_ON      0xAF    //Display Command : on


uint8_t OLED_WriteCommand(I2C_Handle_t *oled, uint8_t cmd) ; 
uint8_t OLED_Display_OFF(I2C_Handle_t *oled) ; 
uint8_t OLED_Display_ON(I2C_Handle_t *oled) ; 
uint8_t OLED_WriteData(I2C_Handle_t *oled, uint8_t data) ;

#endif /*OLED_H_*/