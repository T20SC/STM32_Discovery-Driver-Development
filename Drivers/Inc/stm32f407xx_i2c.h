#ifndef STM32F407XX_I2C_H_
#define STM32F407XX_I2C_H_

#include "stm32f407xx.h"    
#include "../../Utils/Inc/bitmath.h"   
#include "../Inc/stm32f407xx_rcc.h"  
#include "stm32f407xx_nvic.h"


#define I2C_SR1 0U  
#define I2C_SR2 1U 

#define I2C_ACK     0U  //Return Zero for ACK 
#define I2C_NACK    1U  //Return One for NACK

//Communication States
#define I2C_READY       0U 
#define I2C_BUSY_RX     1U 
#define I2C_BUSY_TX     2U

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
    uint8_t I2C_DeviceAddress ;     //7-bit (own) device address (maps to OAR1: ADD[7:1])
    uint8_t I2C_ACKControl ;        //Options at @I2C_ACKControl
    uint16_t I2C_FMDutyCycle ;      //Options at @I2C_FMDutyCycle

}I2C_Config_t; 

typedef struct {

    I2C_RegDef_t *pI2Cx ;           //Holds the Base Address of I2Cx(1:3) Peripheral
    I2C_Config_t I2CConfig ;        //Holds the I2Cx(1:3) Configs 

    /* Interrupt Based Fields */ 
    uint8_t *pTxBuffer ;            //Store TX Buffer Address <App>
    uint8_t *pRxBuffer ;            //Store RX Buffer Address <App>
    uint32_t TxLen;                 //Store TX Length
    uint32_t RxLen;                 //Store RX Length
    uint8_t  DevAddr;               //External Device Address 
    volatile uint8_t TxRxState;     //Store Communication State <I2C_READY , I2C_BUSY_RX , I2C_BUSY_TX>
    uint32_t RxSize;                //Store RX Size
    uint8_t  Sr;                    //Store Repeated Start Value

}I2C_Handle_t;

void I2C_CLK_Control(I2C_RegDef_t *pI2Cx , uint8_t status) ;   // enable/disable the peripheral clock in RCC 
//Status  1-> Enable , 0-> Disable  
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx , uint8_t status) ;   // set/clear PE (CR1)

void I2C_Init(I2C_Handle_t *pI2CHandle) ;                      // clock + frame format + baud + mode, then PE
void I2C_DeInit(I2C_RegDef_t *pI2Cx) ;                         // pulse the RCC reset bit (registers back to default)

uint8_t I2C_MasterSendData(I2C_Handle_t *pI2CHandle , uint8_t *pTxBuffer , uint32_t Len , uint8_t SlaveAddr , uint8_t Sr);  // send data in master mode
uint8_t I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle , uint8_t *pRxBuffer , uint32_t Len , uint8_t SlaveAddr , uint8_t Sr) ;  // receive data in master mode

uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle , uint8_t *pTxBuffer , uint32_t Len , uint8_t SlaveAddr , uint8_t Sr) ; 
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle , uint8_t *pRxBuffer , uint32_t Len , uint8_t SlaveAddr , uint8_t Sr) ;

void I2C_IRQInterrupt_Config(uint8_t IRQNumber , uint8_t status) ;  // enable/disable the NVIC interrupt for I2C
void I2C_IRQPriority_Config(uint8_t IRQNumber , uint8_t IRQPriority) ;  // set the NVIC interrupt priority for I2C 

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle) ;  //IRQ Handling for Event
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle) ;  //IRQ Handling for Error

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName , uint8_t SRx) ;  // read a status flag from SR1 or SR2


#endif //STM32F407XX_I2C_H_