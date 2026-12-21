#include "../../Utils/Inc/num_str.h"   

/*
 * ---------------------------------------------------------
 * Function: uint_to_str
 *
 * Description:
 *      Converts an unsigned 32-bit integer into a
 *      null-terminated decimal string.
 *
 *      Digits are extracted from right to left using
 *      modulo (%) and integer division (/), stored in a
 *      temporary buffer, then copied in reverse order
 *      to produce the correct string representation.
 *
 * Parameters:
 *      buf - Pointer to the destination character buffer.
 *            Must have at least UINT_BUF bytes.
 *
 *      n   - Unsigned 32-bit integer to convert.
 *
 * Returns:
 *      Number of characters written, excluding '\0'.
 *
 * Note:
 *      UINT_BUF must be at least 11 bytes to accommodate
 *      the maximum uint32_t value (4294967295) and '\0'.
 * ---------------------------------------------------------
 */
uint32_t uint_to_str(char *buf, uint32_t n) {
    
    uint32_t i = 0 , len = 0 ; 
    char temp[UINT_BUF] = {0} ; // Max 10 digits for uint32_t + null terminator 

    do { 
        temp[i++] = (char)((n % 10U) + '0') ;  // Convert digit to character
        n /= 10U ;                             // Remove the last digit
    }while(n != 0U) ;  

    while (i != 0) { 
        buf[len++] = temp[--i] ; // Reverse the order of digits 
    } 
    buf[len] = '\0' ; // Null-terminate the string 
} 

/*
 * ---------------------------------------------------------
 * Function: int_to_str
 *
 * Description:
 *      Converts a signed 32-bit integer into a
 *      null-terminated decimal string.
 *
 *      For negative numbers, the minus sign is written
 *      first, then the unsigned conversion function is
 *      called to convert the magnitude of the number.
 *
 *      Unsigned arithmetic is used to safely handle
 *      INT32_MIN (-2147483648), whose positive magnitude
 *      cannot be represented by int32_t.
 *
 * Parameters:
 *      buf - Pointer to the destination character buffer.
 *            Must have at least INT_BUF bytes.
 *
 *      n   - Signed 32-bit integer to convert.
 *
 * Returns:
 *      Number of characters written, excluding '\0'.
 *
 * Note:
 *      INT_BUF must be at least 12 bytes to accommodate
 *      the minimum int32_t value and '\0'.
 * ---------------------------------------------------------
 */
uint32_t int_to_str(char *buf, int32_t n) {
    if (n < 0) { 
        buf[0] = '-' ; // Add negative sign
        return 1U + uint_to_str(buf + 1, 0U - (uint32_t)n) ; // Convert the absolute value
    } 
    else { 
        return uint_to_str(buf, (uint32_t)n) ; // Convert positive number, matching the excpected type for uint_to_str
    }
}

/*
 * ---------------------------------------------------------
 * Function: uint_to_hex_str
 *
 * Description:
 *      Converts an unsigned 32-bit integer into an
 *      8-character, null-terminated hexadecimal string.
 *
 *      Each hexadecimal digit represents 4 bits (one nibble).
 *      The function extracts each nibble using right shifts
 *      and a bitwise AND mask (0xF), then uses a lookup
 *      table to obtain its corresponding ASCII character.
 *
 *      Leading zeros are preserved, so the output always
 *      contains exactly 8 hexadecimal characters.
 *
 * Parameters:
 *      buf - Pointer to the destination character buffer.
 *            Must have at least HEX_BUF bytes.
 *
 *      n   - Unsigned 32-bit integer to convert.
 *
 * Returns:
 *      Does not return a value.
 *
 * Note:
 *      HEX_BUF must be at least 9 bytes to accommodate
 *      8 hexadecimal characters and '\0'.
 * ---------------------------------------------------------
 */
void uint_to_hex_str(char *buf, uint32_t n)
{
    static const char d[] = "0123456789ABCDEF";
    for (uint32_t i = 0; i < 8U; i++) {
        buf[i] = d[(n >> (28U - 4U * i)) & 0xFU]; // Extract each nibble (4 bits) and convert to hex character
    }
    buf[8] = '\0';
}


/*
 * ---------------------------------------------------------
 * Function: uint_to_bin_str
 *
 * Description:
 *      Converts an unsigned 32-bit integer into a
 *      32-character, null-terminated binary string.
 *
 *      Each binary digit represents 1 bit.
 *      The function extracts each bit using right shifts
 *      and a bitwise AND mask (0x1), then adds '0' to
 *      convert the numerical bit (0 or 1) into its
 *      corresponding ASCII character ('0' or '1').
 *
 *      Bits are extracted from the most significant bit
 *      (MSB) to the least significant bit (LSB).
 *
 *      Leading zeros are preserved, so the output always
 *      contains exactly 32 binary characters.
 *
 * Parameters:
 *      buf - Pointer to the destination character buffer.
 *            Must have at least BIN_BUF bytes.
 *
 *      n   - Unsigned 32-bit integer to convert.
 *
 * Returns:
 *      Does not return a value.
 *
 * Note:
 *      BIN_BUF must be at least 33 bytes to accommodate
 *      32 binary characters and '\0'.
 * ---------------------------------------------------------
 */
void uint_to_bin_str(char *buf, uint32_t n)
{
    for (uint32_t i = 0; i < 32U; i++) {
        buf[i] = (char)('0' + ((n >> (31U - i)) & 1U)); 
    }
    buf[32] = '\0';
}