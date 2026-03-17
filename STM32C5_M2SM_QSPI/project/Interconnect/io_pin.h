/**
  ******************************************************************************
  * @file    io_pin.h (Alternate way to implement IO APIs to make things more intuitive)
  * @author  S.Ma
  * @brief   ...
  * 
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
#ifndef IO_PIN_H
#define IO_PIN_H

typedef enum {
  IO_PULL_NO_INIT = 0,  // leave pull up/down config unchanged
  IO_NOPULL = 1,        // PUPDR = 00
  IO_PULLUP = 2,        // PUPDR = 01
  IO_PULLDOWN = 3,      // PUPDR = 10
  IO_PULL_MAX,
} IO_Pull_t;

typedef enum {
  IO_MODE_NO_INIT = 0,  // leave MODER bits unchanged
  IO_INPUT = 1,         // MODER = 00
  IO_OUTPUT = 2,        // MODER = 01
  IO_SIGNAL = 3,        // MODER = 10
  IO_ANALOG = 4,        // MODER = 11
  IO_MODE_MAX,
} IO_Mode_t;

typedef enum {
  IO_DRIVE_NO_INIT = 0, // leave output type unchanged
  IO_PUSHPULL = 1,
  IO_OPENDRAIN = 2,
  IO_DRIVE_MAX,
} IO_Drive_t;

typedef enum {
  IO_SPEED_NO_INIT, // leave speed settings unchanged
  IO_SPEED_00,
  IO_SPEED_01,
  IO_SPEED_02,
  IO_SPEED_03,
  IO_SPEED_MAX,
} IO_Speed_t;

typedef enum {
  IO_ODR_NO_INIT, // leave the pin output level unchanged
  IO_ODR_LOW,   // Set the pin low before turning it as output
  IO_ODR_HIGH,  // Set the pin high before turning it as output
} IO_Odr_t;

// This is the basic structure to describe port + pin(s) for LL when optimising
// some helper functions to convert pads to rawportpads
typedef struct {        // store the LL PORT and pin mask in RAM for direct reuse
   GPIO_TypeDef* pPort;
   uint16_t bfPin;
} FastPortPins_t; // only one pin

typedef enum {
  EXTI_NO_EDGE = 0,
  EXTI_RISING_EDGE = 1,
  EXTI_FALLING_EDGE = 2,
  EXTI_BOTH_EDGES = 3 
} EXTI_Edge_t;
    
typedef enum { 
  EXTI_CHANNEL_NOTRIGGER = 0,
  EXTI_CHANNEL_TRIGGER_INTERRUPT = 1, // bit field use
  EXTI_CHANNEL_TRIGGER_EVENT = 2, // bit field use
  EXTI_CHANNEL_TRIGGER_ALL = 3 // bit field use
} EXTI_Channel_Trigger_t;

typedef struct  { 
// in increasing bit position 0.... 31
  EXTI_Edge_t Edge : 2; // 
  EXTI_Channel_Trigger_t Trigger : 2; // static
} EXTI_Config_t; // should fit a single 32 bit core register.


//#define PinName2PinMask(P) (((uint32_t) 1)<<(P & 0x0F)) // this can be replaced by a ROM LUT (wait state dependent except ROM)
//#define PinName2Port(P) Ports[(P>>4)&0x07]
//#define Pin2PortPin(P)  PinName2Port(P), PinName2PinMask(P)

typedef struct
  { // in increasing bit position 0.... 31
    IO_Mode_t Mode : 3; // 
    IO_Pull_t Pull : 3; // static
    IO_Drive_t Drive : 2; // static
    IO_Speed_t Speed : 3; // static
//    uint32_t Alternate : 5; // next byte
    IO_Odr_t Odr : 2; // default output level register
    STM32_SignalName_t Signal; // for alternate functions
//    uint8_t Remapped : 4; // swap pin position, swap RxTx swap MisoMosi (this requires special handling, not provided by default, refer to peripheral control bit affecting the pad configuration)
//    uint32_t MultiBondedGroup : 3; // up to 16 groups of multibonding functional IO (STM32C0)
}PinConfig_t; // less than 32 bits

/* Reminder on how to define a pin settings:
const IO_Pin_t MyBoardSignal = { PA_5, {.Mode = IO_, .Pull = IO_, .Drive = IO_, .Speed = IO_SPEED_, .Odr = IO_}, 0 };
*/

typedef struct { // This can be placed in RAM
  PinName_t PinName; //  This can be 8 bit if less than 256 pins
  PinConfig_t Config; // This can be 32 bit configuration settings
} IO_Pin_t;

int32_t IO_PinInit(IO_Pin_t  *pIO_Pin);
int32_t IO_PinDeInit(PinName_t PinName);
int32_t IO_PinGet(PinName_t PinName);
int32_t IO_PinSetHigh(PinName_t PinName);
int32_t IO_PinSetLow(PinName_t PinName);

int32_t IO_PinSet(PinName_t PinName, hal_gpio_pin_state_t PinState);
int32_t IO_PinToggle(PinName_t PinName);
//HAL_StatusTypeDef IO_PinLock(PinName_t PinName);
//void HAL_IO_EXTI_IRQHandler(PinName_t PinName); // moved to EXTI driver
//void HAL_IO_EXTI_Rising_Callback(PinName_t PinName); 
//void HAL_IO_EXTI_Falling_Callback(PinName_t PinName);

int32_t IO_AddPinToFastPortPins(PinName_t PinName, FastPortPins_t* pRPP ); // convert HAL pin to pins for LL allowing multiple PortPins operations
int32_t IO_ClearFastPortPins(FastPortPins_t* pRPP); // we could create a "pad string" with termination character for simple passing parameter
int32_t IO_CreateFastPortPinsFromPins(FastPortPins_t* pRPP, PinName_t* pPinNames);

void IO_FastPinSetHigh(FastPortPins_t* FastPin);
void IO_FastPinSetLow(FastPortPins_t* FastPin);
uint32_t IO_FastPinGet(FastPortPins_t* FastPin);

int32_t IO_EXTI_Config(PinName_t PinName, EXTI_Config_t EXTI_Config);
int32_t IO_EXTI_DeInit(PinName_t PinName);

uint32_t PinSignal2PPP(IO_Pin_t* pPin); // must be alternate function mode to get a valid PPP, otherwise 0 as error.

#endif
