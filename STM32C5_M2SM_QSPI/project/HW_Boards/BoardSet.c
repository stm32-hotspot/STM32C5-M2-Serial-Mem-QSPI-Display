/**
  ******************************************************************************
  * @file           : BoardSet.c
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
#include "main.h"
#include "commons.h"

// make a functional struct of struct which uses pointers' NULL value for "not available"

int32_t Board_Init(void) { // top level API for main.c
  
 Board_IO_Init();
 Board_I2C_MasterIO_Init();
 Board_Signal_Init();
 return 0;
}
  
uint32_t Minbps = 50000; // minimum acceptable bit per second required
uint32_t Maxbps = 100000;//400000 // max bitrate
uint32_t gresult = 0;
void Board_I2C_MasterIO_Init(void) { // This is the init for this module, call it from main or else

  I2C_MasterIO_Init(&gI2C_Arduino);
  I2C_MasterIO_ConfigHW(&gI2C_Arduino, (IO_Pin_t*) &SDA_Arduino, (IO_Pin_t*) &SCL_Arduino);
  I2C_MasterIO_ConfigTimings(&gI2C_Arduino, Minbps, Maxbps);  

  I2C_MasterIO_Init(&gI2C_M2SM);
  I2C_MasterIO_ConfigHW(&gI2C_M2SM, (IO_Pin_t*) &SDA_M2SM, (IO_Pin_t*) &SCL_M2SM);
  I2C_MasterIO_ConfigTimings(&gI2C_M2SM, Minbps, Maxbps);  

  // The brute force calibration with 96MHz core is 0.2 seconds
  // A different algo with binary search would probably work if we don't really toggle the IO (affect slaves with too high speed)
  //ErrorRecovery(&gI2C_Bus_Sensor);
  
  //while(1); 
  Board_I2C_MasterIO_Test();// for bringup scan all
}
 
void Board_I2C_MasterIO_Test(void) { // this function sweeps all slave addresses on one bus.
  uint16_t StartAdr;
  // we sweep the slaves
  
  do {
    StartAdr = 0;
    while(StartAdr = I2C_MasterIO_FindNextSlaveByAddress(&gI2C_Arduino, StartAdr)) {

        gSlaveSweep = StartAdr; // breakpoint here to stop as soon as one slave is detected
        NOPs(1); // put breakpoint here
    }; // when StartAdr == 0, it means the sweep is over
    
    NOPs(1); // breakpoint hook to view gSlaveSweep
  } while(0);

  do {
    StartAdr = 0;
    while(StartAdr = I2C_MasterIO_FindNextSlaveByAddress(&gI2C_M2SM, StartAdr)) {

        gSlaveSweep = StartAdr; // breakpoint here to stop as soon as one slave is detected
        NOPs(1); // put breakpoint here
    }; // when StartAdr == 0, it means the sweep is over
    
    NOPs(1); // breakpoint hook to view gSlaveSweep
  } while(0);
}
