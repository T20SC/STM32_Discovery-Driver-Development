#ifndef STM32F407XX_I2C_H_
#define STM32F407XX_I2C_H_

#include "stm32f407xx.h"    
#include "../../Utils/Inc/bitmath.h"

/*=== I2C SCL Speed ===*/
#define I2C_SCL_SPEED_S_100K   100000U   //Standard Mode 100Khz
#define I2C_SCL_SPEED_F_200K   200000U   //Fast Mode 200khz
#define I2C_SCL_SPEED_F_400K   400000U   //Fast Mode 400Khz 
/*==========================*/ 

/*=== I2C ACK Control ===*/ 
#define I2C_ACK_ENABLE         1U      //ACK Enable (CR1: ACK = 1)
#define I2C_ACK_DISABLE        0U      //ACK Disable (CR1: ACK = 0)
/*==========================*/ 

/*=== I2C Fast Mode Duty Cycle ===*/
#define I2C_FM_DUTY_2          0U      //Duty Cycle 2 (CCR: DUTY = 0)
#define I2C_FM_DUTY_16_9       1U      //Duty Cycle 16/9 (CCR: DUTY = 1)
/*==========================*/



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