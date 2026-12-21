#include "../Devices/Inc/uart_serial.h" 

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