#ifndef UART_SERIAL_H_ 
#define UART_SERIAL_H_ 

#include "../../Drivers/Inc/stm32f407xx_uart.h"
#include "../../Utils/Inc/num_str.h" 

void Serial_Begin(uint32_t baud);        /* sets up UART4 on PC10, call once */

void Serial_Print(const char *s);
void Serial_Println(const char *s);      /* text, then a new line */
void Serial_Newline(void);

void Serial_PrintUInt(uint32_t n);
void Serial_PrintInt (int32_t  n);
void Serial_PrintHex (uint32_t n);
void Serial_PrintBin (uint32_t n);

#endif /* UART_SERIAL_H_ */