#include "../../Utils/Inc/num_str.h"  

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

uint32_t int_to_str(char *buf, int32_t n) {
    if (n < 0) { 
        buf[0] = '-' ; // Add negative sign
        return 1U + uint_to_str(buf + 1, 0U - (uint32_t)n) ; // Convert the absolute value
    } 
    else { 
        return uint_to_str(buf, (uint32_t)n) ; // Convert positive number, matching the excpected type for uint_to_str
    }
}