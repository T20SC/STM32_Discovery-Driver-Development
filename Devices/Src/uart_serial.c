#include "../../Devices/Inc/uart_serial.h"  
#include "../../Utils/Inc/num_str.h"
#include "../../Drivers/Inc/stm32f407xx_uart.h" 

static UART_Handle_t huart;              /* UART4 settings, private to this file */ 

/*=======================================================================
 * @fn          - Serial_Begin
 * @brief       - Initializes UART4 for serial communication using the
 *                specified baud rate.
 *
 *                Configures GPIOC Pin 10 (PC10) as the alternate
 *                function pin for UART4 TX, enables the GPIOC and
 *                UART4 peripheral clocks, and initializes UART4
 *                with the required communication settings.
 *
 * @param[in]   - baud: The baud rate to be used for serial communication
 *                (e.g., 9600, 115200).
 *
 * @return      - Does not return a value.
 *
 * @note        - UART4 is configured in TX-only mode with:
 *                - Word Length: 8 bits
 *                - Parity: None
 *                - Stop Bits: 1
 *                - Hardware Flow Control: Disabled
 *                - Oversampling: 16
 *
 *                - PC10 is configured as UART4 TX.
 *                - The UART4 peripheral clock must be enabled before
 *                  initializing the peripheral.
 *=====================================================================*/
void Serial_Begin(uint32_t baud)
{
    /* PC10 = UART4 TX */
    GPIO_Handle_t pin = {0};
    pin.pGPIOx = GPIOC;
    pin.GPIO_PinConfig.GPIO_Pin_Number  = GPIO_PIN_10;
    pin.GPIO_PinConfig.GPIO_Pin_Mode    = GPIO_MODE_AF;
    pin.GPIO_PinConfig.GPIO_AltFun_Mode = GPIO_AF_UART4;
    GPIO_CLK_Control(GPIOC, ENABLE);
    GPIO_Init(&pin);

    /* UART4 settings */
    huart.pUARTx = UART4;
    huart.UARTConfig.UART_BaudRate      = baud;
    huart.UARTConfig.UART_WordLength    = UART_WordLength_8;
    huart.UARTConfig.UART_ParityControl = UART_ParityControl_None;
    huart.UARTConfig.UART_NStopBits     = UART_NStopBits_1;
    huart.UARTConfig.UART_Mode          = UART_Mode_TX;
    huart.UARTConfig.UART_HWFlowControl = UART_HW_FC_NONE;
    huart.UARTConfig.UART_OverSampling  = UART_OVER_16;
    UART_CLK_Control(UART4, ENABLE);
    UART_Init(&huart);
}

/*=======================================================================
 * @fn          - Serial_Print
 * @brief       - Transmits a null-terminated string through UART4.
 *
 *                Calculates the length of the input string by iterating
 *                through its characters until the null terminator ('\0')
 *                is reached, then sends the string using UART_SendData().
 *
 * @param[in]   - s: Pointer to the null-terminated string to transmit.
 *
 * @return      - Does not return a value.
 *
 * @note        - The function uses the global UART handle (huart)
 *                initialized by Serial_Begin().
 *
 *                - The null terminator is not transmitted.
 *                - UART_SendData() sends the string as a sequence
 *                  of bytes using UART4.
 *=====================================================================*/
void Serial_Print(const char *s)
{
    uint32_t len = 0;
    while (s[len] != '\0') { 
        len++;
    }
    UART_SendData(&huart, (uint8_t *)s, len);
} 

/*=======================================================================
 * @fn          - Serial_Newline
 * @brief       - Sends a carriage return followed by a line feed
 *                through UART4 to move the terminal cursor to the
 *                beginning of the next line.
 *
 * @param[in]   - None.
 *
 * @return      - Does not return a value.
 *
 * @note        - Uses Serial_Print() to transmit the "\r\n" sequence.
 *                - '\r' moves the cursor to the beginning of the line.
 *                - '\n' moves the cursor down to the next line.
 *=====================================================================*/
void Serial_Newline(void) { 
    Serial_Print("\r\n"); 
} 

/*=======================================================================
 * @fn          - Serial_Println
 * @brief       - Transmits a null-terminated string through UART4
 *                followed by a newline sequence.
 *
 * @param[in]   - s: Pointer to the null-terminated string to transmit.
 *
 * @return      - Does not return a value.
 *
 * @note        - Calls Serial_Print() to transmit the string, followed
 *                by Serial_Newline() to move the terminal cursor to
 *                the beginning of the next line.
 *                - The newline sequence consists of "\r\n".
 *=====================================================================*/
void Serial_Println(const char *s) { 
    Serial_Print(s); 
    Serial_Newline(); 
}

/*=======================================================================
 * @fn          - Serial_PrintUInt
 * @brief       - Converts an unsigned 32-bit integer into a
 *                null-terminated decimal string and transmits it
 *                through UART4.
 *
 * @param[in]   - n: Unsigned 32-bit integer to convert and transmit.
 *
 * @return      - Does not return a value.
 *
 * @note        - Uses uint_to_str() to convert the integer into
 *                ASCII decimal characters.
 *                - Uses Serial_Print() to transmit the resulting string.
 *                - UINT_BUF must provide enough space for the maximum
 *                  uint32_t value (10 digits + '\0' = 11 bytes).
 *=====================================================================*/
void Serial_PrintUInt(uint32_t n) { 
    char b[UINT_BUF];
    uint_to_str(b, n); 
    Serial_Print(b); 
} 

/*=======================================================================
 * @fn          - Serial_PrintInt
 * @brief       - Converts a signed 32-bit integer into a
 *                null-terminated decimal string and transmits it
 *                through UART4.
 *
 * @param[in]   - n: Signed 32-bit integer to convert and transmit.
 *
 * @return      - Does not return a value.
 *
 * @note        - Uses int_to_str() to convert the integer into
 *                ASCII decimal characters.
 *               - Supports both positive and negative values.
 *               - NUM_INT_BUF must be at least 12 bytes to
 *                 accommodate the maximum negative value
 *                  (-2147483648) and '\0'.
 *=====================================================================*/
void Serial_PrintInt(int32_t n)
{
    char b[INT_BUF];
    int_to_str(b, n);
    Serial_Print(b);
}

/*=======================================================================
 * @fn          - Serial_PrintHex
 * @brief       - Converts an unsigned 32-bit integer into an
 *                8-character, null-terminated hexadecimal string
 *                and transmits it through UART4.
 *
 * @param[in]   - n: Unsigned 32-bit integer to convert and transmit.
 *
 * @return      - Does not return a value.
 *
 * @note        - Uses uint_to_hex_str() to convert the integer into
 *                ASCII hexadecimal characters.
 *               - The output always contains exactly 8 hexadecimal
 *                 digits, including leading zeros.
 *               - HEX_BUF must be at least 9 bytes to
 *                 accommodate 8 characters and '\0'.
 *=====================================================================*/
void Serial_PrintHex(uint32_t n)
{
    char b[HEX_BUF];
    uint_to_hex_str(b, n);
    Serial_Print(b);
}

/*=======================================================================
 * @fn          - Serial_PrintBin
 * @brief       - Converts an unsigned 32-bit integer into a
 *                32-character, null-terminated binary string
 *                and transmits it through UART4.
 *
 * @param[in]   - n: Unsigned 32-bit integer to convert and transmit.
 *
 * @return      - Does not return a value.
 *
 * @note        - Uses uint_to_bin_str to convert the integer into
 *                ASCII binary characters.
 *               - The output always contains exactly 32 binary
 *                  digits, including leading zeros.
 *               - BIN_BUF must be at least 33 bytes to
 *                  accommodate 32 characters and '\0'.
 *=====================================================================*/
void Serial_PrintBin(uint32_t n)
{
    char b[BIN_BUF];
    uint_to_bin_str(b, n);
    Serial_Print(b);
}