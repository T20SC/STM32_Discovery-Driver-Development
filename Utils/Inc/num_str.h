#ifndef NUM_STR_H_
#define NUM_STR_H_  

#define UINT_BUF   11U    /* 10 digits + null terminator : 4294967295 */ 
#define INT_BUF    12U    /* 11 digits + null terminator : -2147483648 to 2147483647 */
#define HEX_BUF     9U    /* 8 digits */
#define BIN_BUF    33U    /* 32 digits */

#include <stdint.h>

uint32_t uint_to_str(char *buf, uint32_t n) ; 
uint32_t int_to_str(char *buf, int32_t n) ; 
void uint_to_hex_str(char *buf, uint32_t n) ; 
void uint_to_bin_str(char *buf, uint32_t n) ;

#endif /* NUM_STR_H_ */