/**
  ******************************************************************************
  * @file           : BoardSet.h
  * @brief          : Defines the board(s) initialisation and tests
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

#ifndef _BOARDSET_H_
#define _BOARDSET_H_

// Green Naquada (itteration 2)
//#define MB2095B_MCU // Sensor part cut off with carrier board assumed to be plugged in (IO configured for it)
#define MB2310_ALONE // Uncut

//=================================================
#ifdef MB2310_ALONE // NUCLEO-C5 HW board elements description
#include "MB2310.h"
#endif

int32_t Board_IO_Init(void); // defined in the corresponding board MBxxx file 
int32_t Board_Signal_Init(void); // defined in the corresponding board MBxxx file

int32_t Board_Init(void); // top level API for main.c
extern uint8_t gSlaveSweep; // To radar sweep I2C slave addresses in debug mode and find out which slave ACK on the bus

void Board_I2C_MasterIO_Init(void); 
void Board_I2C_MasterIO_Test(void);
extern I2C_MasterIO_t gI2C_Bus;

#endif