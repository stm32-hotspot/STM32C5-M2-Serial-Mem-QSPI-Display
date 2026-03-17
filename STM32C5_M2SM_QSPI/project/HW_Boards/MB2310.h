
/**
  ******************************************************************************
  * @file           : MB2210.h
  * @brief          : Defines the board elements and initialisation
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

#ifndef _MB2310_H_
#define _MB2310_H_

#include "MB2310_NET.h" // This is the converted board netlist in C for interconnect info

typedef enum { // Decribes the LEDs (including the 2 from M2/SerialMem add-on boards)
  NO_LED = 0,
  LED_1, // missing
  LED_2, // missing
  LED_3, // missing
  M2SM_LED_1, // missing
  M2SM_LED_2, // missing
  
} LED_Names_t;

extern uint8_t LED_COUNT;

extern I2C_MasterIO_t gI2C_Arduino; // Describe the I2C bus going to Arduino Uno connector
extern const IO_Pin_t SDA_Arduino;
extern const IO_Pin_t SCL_Arduino;

extern I2C_MasterIO_t gI2C_M2SM; // Describe the I2C bus going to M2/SerialMem connector
extern const IO_Pin_t SDA_M2SM;
extern const IO_Pin_t SCL_M2SM;

//extern const IO_Pin_t UserKeyPin_ANALOG;
//extern const IO_Pin_t UserKeyPin_EXTI;

// This describe the I2C serial memory from M2/SerialMem add-on boards
extern I2C_SlaveDevice_t gM2SM_M24256D;
extern I2C_SlaveDevice_t gM2SM_M24256D_ID;
extern EEP_t M2SM_M24256D;

extern Push_Button_t* PushButtons[];

#endif