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

/*
 * SSD1306 commands (128x64 module)
 * "next byte" values are also sent as COMMANDS, not data.
 *
 * ON / OFF
 *   AE  Screen off. The chip stays awake and keeps its memory.
 *   AF  Screen on. Shows the picture.
 *
 * TIMING AND POWER
 *   D5  How fast the screen redraws itself.
 *       Next byte: 80 (normal speed).
 *   A8  How many rows the screen has.
 *       Next byte: rows - 1, so 3F for 64 rows.
 *   8D  Built-in voltage booster. The pixels need more voltage
 *       than you supply. Off = black screen.
 *       Next byte: 14 (on).
 *   81  Brightness.
 *       Next byte: 00 (dim) to FF (bright).
 *   D9  How long each pixel is prepared before lighting.
 *       Next byte: F1 (usual value).
 *   DB  Voltage that keeps the other rows dark.
 *       Next byte: 40 (usual value).
 *
 * WHICH WAY THE PICTURE FACES
 *   A1  Sets left/right. A0 is the mirror of it.
 *   C8  Sets top/bottom. C0 is the mirror of it.
 *   DA  Tells the chip how the rows are wired inside.
 *       Next byte: 12 (for 128x64).
 *   D3  Moves the picture up/down to correct wiring.
 *       Next byte: 00 (no move).
 *   40  Which memory row appears at the top. Change to scroll.
 *
 * WHERE YOUR BYTES GO
 *   20  Which way the cursor moves after each byte.
 *       Next byte: 00 (right, then next page down).
 *   21  Left and right edges of the drawing box.
 *       Next 2 bytes: first column, last column.
 *   22  Top and bottom edges of the drawing box.
 *       Next 2 bytes: first page, last page.
 *
 * WHAT IS SHOWN
 *   A4  Show what is in memory (normal).
 *   A5  Light every pixel, to test the screen.
 *   A6  Normal: 1 = lit.
 *   A7  Inverted: 0 = lit.
 */

#define DISPLAY_OFF     0xAE    //Display Command : 0ff
#define DISPLAY_ON      0xAF    //Display Command : on

#define SET_CLOCK_DIV           0xD5
#define SET_MUX_RATIO           0xA8
#define SET_DISPLAY_OFFSET      0xD3
#define SET_START_LINE          0x40    /* line 0 */
#define SET_CHARGE_PUMP         0x8D
#define SET_ADDR_MODE           0x20
#define SET_SEG_REMAP           0xA1
#define SET_COM_SCAN_DEC        0xC8
#define SET_COM_PINS            0xDA
#define SET_CONTRAST            0x81
#define SET_PRECHARGE           0xD9
#define SET_VCOMH               0xDB
#define DISPLAY_FROM_RAM        0xA4
#define DISPLAY_ALL_ON          0xA5    /* test only */
#define DISPLAY_NORMAL          0xA6
#define SET_COLUMN_RANGE        0x21
#define SET_PAGE_RANGE          0x22

/* Values (128x64) */
#define CLOCK_DIV_DEFAULT       0x80
#define MUX_RATIO_64            0x3F
#define DISPLAY_OFFSET_NONE     0x00
#define CHARGE_PUMP_ENABLE      0x14
#define ADDR_MODE_HORIZONTAL    0x00
#define COM_PINS_128X64         0x12
#define CONTRAST_DEFAULT        0xCF
#define PRECHARGE_INTERNAL_VCC  0xF1
#define VCOMH_DEFAULT           0x40

#define COLUMN_FIRST            0x00
#define COLUMN_LAST             0x7F
#define PAGE_FIRST              0x00
#define PAGE_LAST               0x07      


uint8_t OLED_WriteCommand(I2C_Handle_t *oled, uint8_t cmd) ; 
uint8_t OLED_Display_OFF(I2C_Handle_t *oled) ; 
uint8_t OLED_Display_ON(I2C_Handle_t *oled) ; 
uint8_t OLED_WriteData(I2C_Handle_t *oled, uint8_t data) ; 
uint8_t OLED_Init(I2C_Handle_t *oled) ;

#endif /*OLED_H_*/