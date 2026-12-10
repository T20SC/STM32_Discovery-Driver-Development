#ifndef STM32F407XX_I2C_H_
#define STM32F407XX_I2C_H_

#include "stm32f407xx.h"    
#include "../../Utils/Inc/bitmath.h"

typedef struct {

    uint32_t I2C_SCLSpeed ;         //Options at @I2C_SCLSpeed
    uint8_t I2C_DeviceAddress ;     //7-bit device address (maps to OAR1: ADD[7:1])
    uint8_t I2C_ACKControl ;        //Options at @I2C_ACKControl
    uint16_t I2C_FMDutyCycle ;      //Options at @I2C_FMDutyCycle

}I2C_Config_t; 

typedef struct {

    I2C_RegDef_t *pI2Cx ;           //Holds the Base Address of I2Cx(1:3) Peripheral
    I2C_Config_t I2CConfig ;        //Holds the I2Cx(1:3) Configs
    
}I2C_Handle_t;

#endif //STM32F407XX_I2C_H_