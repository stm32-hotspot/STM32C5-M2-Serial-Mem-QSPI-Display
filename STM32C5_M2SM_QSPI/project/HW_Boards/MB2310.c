
/**
  ******************************************************************************
  * @file           : MB2210.c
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

#include "main.h"
#include "commons.h"
//#include "M2SM_EEP_PNP.h"


/* Helper macro to simplify IO_Pin_t declarations */
#define IO_PIN_DEF(_pin, _mode, _pull, _drive, _speed, _odr, _signal) \
  { .PinName = (_pin),                                               \
    .Config  = {                                                     \
      .Mode   = (_mode),                                            \
      .Pull   = (_pull),                                            \
      .Drive  = (_drive),                                           \
      .Speed  = (_speed),                                           \
      .Odr    = (_odr),                                             \
      .Signal = (_signal),                                          \
    }                                                                \
  }

/* For unknown/unconfigured pins: */
#define IO_PIN_TBD(_pin) \
  IO_PIN_DEF((_pin), IO_MODE_NO_INIT, IO_PULL_NO_INIT, IO_DRIVE_NO_INIT, \
             IO_SPEED_NO_INIT, IO_ODR_NO_INIT, NO_SIGNAL)

// HERE we define all the pins of the MCU for the corresponding board

#ifdef MB2310_ALONE

//===================

I2C_MasterIO_t gI2C_Arduino; // Same I2C bus for both Arduino and M2SM
const IO_Pin_t SDA_Arduino = { CN5_9, {.Mode = IO_OUTPUT, .Pull = IO_PULLUP, .Drive = IO_OPENDRAIN, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH} };
const IO_Pin_t SCL_Arduino = { CN5_10, {.Mode = IO_OUTPUT, .Pull = IO_PULLUP, .Drive = IO_OPENDRAIN, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH} };

I2C_MasterIO_t gI2C_M2SM; // Same I2C bus for both Arduino and M2SM
const IO_Pin_t SDA_M2SM = { CN19_58, {.Mode = IO_OUTPUT, .Pull = IO_PULLUP, .Drive = IO_OPENDRAIN, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH} };
const IO_Pin_t SCL_M2SM = { CN19_60, {.Mode = IO_OUTPUT, .Pull = IO_PULLUP, .Drive = IO_OPENDRAIN, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH} };


//const IO_Pin_t UserKeyPin_ANALOG =      { PD_11, { .Mode = IO_ANALOG, .Pull = IO_NOPULL, .Speed = IO_SPEED_01 } }; // as digital push-in button, can also be used as analog keyboard...
//const IO_Pin_t UserKeyPin_EXTI =        { PD_11, { .Mode = IO_INPUT, .Pull = IO_NOPULL, .Speed = IO_SPEED_01 } }; // as digital push-in button, can also be used as analog keyboard...

const IO_Pin_t QSPI_IO0 = {  CN19_37, { .Mode = IO_SIGNAL, .Signal = XSPI1_IO0, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_IO1 = {  CN19_35, { .Mode = IO_SIGNAL, .Signal = XSPI1_IO1, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_IO2 = {  CN19_34, { .Mode = IO_SIGNAL, .Signal = XSPI1_IO2, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_IO3 = {  CN19_32, { .Mode = IO_SIGNAL, .Signal = XSPI1_IO3, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_NCS = {  CN19_22, { .Mode = IO_SIGNAL, .Signal = XSPI1_NCS1, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_CLK = {  CN19_41, { .Mode = IO_SIGNAL, .Signal = XSPI1_CLK, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   

const IO_Pin_t QSPI_IO4 =  { CN19_31, { .Mode = IO_SIGNAL, .Signal = XSPI1_IO4, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_IO5 =  { CN19_28, { .Mode = IO_SIGNAL, .Signal = XSPI1_IO5, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_IO6 =  { CN19_26, { .Mode = IO_SIGNAL, .Signal = XSPI1_IO6, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_IO7 =  { CN19_27, { .Mode = IO_SIGNAL, .Signal = XSPI1_IO7, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_DQS =  { CN19_25, { .Mode = IO_SIGNAL, .Signal = XSPI1_DQS, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
const IO_Pin_t QSPI_NCLK = { CN19_43, { .Mode = IO_SIGNAL, .Signal = XSPI1_NCLK, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
  
// Power contorl of memories
const IO_Pin_t QSPI_LDOEN =  { CN19_18, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   // SPI_SCK shared as LDO2_EN for BLUE BOARDS

//const IO_Pin_t QSPI_LDO1EN = { PE_0,  { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_LOW } };   // SPI_SCK shared as LDO2_EN
//const IO_Pin_t QSPI_LDO2EN = { PA_15, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_LOW } };   // SPI_SCK shared as LDO2_EN

const IO_Pin_t QSPI_LED1 /* GREEN */ = { CN19_42, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_LOW } };   // LED is on when output low
const IO_Pin_t QSPI_LED2 /* RED */   = { CN19_38, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_LOW } };   // LED is on when output low

// use PCB node name
//IO_Pin_t STLK_VCP_RX = { PA_2, { .Mode = IO_SIGNAL, .Drive = IO_PUSHPULL, .Pull = IO_PULLUP, .Speed = IO_SPEED_03, .Signal = USART2_TX } };
//IO_Pin_t STLK_VCP_TX = { PA_3, { .Mode = IO_SIGNAL, .Drive = IO_PUSHPULL, .Pull = IO_PULLUP, .Speed = IO_SPEED_03, .Signal = USART2_RX } };

//  const IO_Pin_t QSPI_NCS_DEBUG = {  /*U11_1*/  PE_11, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   


const IO_Pin_t LCD_BL_EN = { CN19_17, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   // LED is on when output high

const IO_Pin_t QSPI_NCS2 = {  PE_0, { .Mode = IO_SIGNAL, .Signal = XSPI1_NCS2, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH } };   
  
//==== user push button

const IO_Pin_t UserButtonPin = { B1_1, { .Mode = IO_INPUT, .Pull = IO_PULLDOWN } };
const IO_Pin_t BootButtonPin = { PH_2, { .Mode = IO_INPUT, .Pull = IO_PULLDOWN } }; // PH0 in netlist, strange.

Push_Button_t UserButton = { .pPin = (IO_Pin_t*)&UserButtonPin, .PreviousLevel = 0, .LatestLevel = 0, .PressedLevel = 1 };
Push_Button_t BootButton = { .pPin = (IO_Pin_t*)&BootButtonPin, .PreviousLevel = 0, .LatestLevel = 0, .PressedLevel = 1 };

Push_Button_t* PushButtons[] = { &UserButton, &BootButton, 0 };

//================== LEDs

const IO_Pin_t LED1_AsOutput = {  PA_5, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_01, .Odr = IO_ODR_HIGH } }; // LED6
const IO_Pin_t LED1_AsPWM =    {  PA_5, { .Mode = IO_SIGNAL, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH, .Signal = TIM2_CH1 } }; 

const IO_Pin_t LED2_AsOutput = {  LD2_2, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_01, .Odr = IO_ODR_HIGH } }; // LED2
const IO_Pin_t LED2_AsPWM =    {  LD2_2, { .Mode = IO_SIGNAL, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH, .Signal = TIM4_CH2 } }; 

const IO_Pin_t LED3_AsOutput = {  LD3_2, { .Mode = IO_OUTPUT, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_01, .Odr = IO_ODR_HIGH } }; // LED3
const IO_Pin_t LED3_AsPWM =    {  LD3_2, { .Mode = IO_SIGNAL, .Drive = IO_PUSHPULL, .Pull = IO_NOPULL, .Speed = IO_SPEED_03, .Odr = IO_ODR_HIGH, .Signal = TIM4_CH3 } }; 


TimedLED_t TimedLEDs[] = { // LEDs are off and not blinking by default
  { 0, 0, 0, 0,  0, 0,},
//  { (IO_Pin_t*) &LED1_AsOutput, 0, 0, 0,  0, 1,   }, //1 // inverted LED
//  { (IO_Pin_t*) &LED2_AsOutput, 0, 0, 0,  0, 0,   }, //2    
//  { (IO_Pin_t*) &LED3_AsOutput, 0, 0, 0,  0, 0,   }, //3
  { (IO_Pin_t*) &LED1_AsPWM, 0, 0, 0,  0, 1,   }, //1 // inverted LED
  { (IO_Pin_t*) &LED2_AsPWM, 0, 0, 0,  0, 0,   }, //2    
  { (IO_Pin_t*) &LED3_AsPWM, 0, 0, 0,  0, 0,   }, //3
  { (IO_Pin_t*) &QSPI_LED1, 0, 0, 0,  0, 0,   }, //4  // M2SM LED1
  { (IO_Pin_t*) &QSPI_LED2, 0, 0, 0,  0, 0,   }, //5  // M2SM LED2  
};

uint8_t LED_COUNT = countof(TimedLEDs);  
  
int32_t Board_IO_Init(void) {

  for(int i=0; i<BUTTONS_COUNT; i++) {
    if(PushButtons[i] == 0) break;
    IO_PinInit((IO_Pin_t*) (PushButtons[i]->pPin));
  }
  
  IO_PinInit((IO_Pin_t*)&LCD_BL_EN);
  // Init OSPI interface
  IO_PinInit((IO_Pin_t*)&QSPI_IO0);
  IO_PinInit((IO_Pin_t*)&QSPI_IO1);
  IO_PinInit((IO_Pin_t*)&QSPI_IO2);
  IO_PinInit((IO_Pin_t*)&QSPI_IO3);
  IO_PinInit((IO_Pin_t*)&QSPI_NCS);
  IO_PinInit((IO_Pin_t*)&QSPI_CLK);
  
  IO_PinInit((IO_Pin_t*)&QSPI_NCS2);

  // CARRIER BOARD GOING SIGNALS TO M2/SerialMem
  // Activate serial memory power
  do {
    IO_PinInit((IO_Pin_t*)&QSPI_LDOEN);
//    IO_PinInit((IO_Pin_t*)&QSPI_LDO1EN);
//    IO_PinInit((IO_Pin_t*)&QSPI_LDO2EN);
//    IO_PinSetLow(QSPI_LDO1EN.PinName);
//    IO_PinSetLow(QSPI_LDO2EN.PinName);
    IO_PinSetLow(QSPI_LDOEN.PinName); // blue boards
    HAL_Delay(250);  // Cycle power off power on to reset any memory (even if they don't have a reset)
//    IO_PinSetHigh(QSPI_LDO1EN.PinName);
//    IO_PinSetHigh(QSPI_LDO2EN.PinName);
    IO_PinSetHigh(QSPI_LDOEN.PinName); // blue boards
//    HAL_Delay(500);
  }while(0);
  
//  IO_PinInit((IO_Pin_t*)&QSPI_NCS_DEBUG);
  while(0) { // NCS was poor contact and sometime stay low at memory side. This is to debug...
/*
    IO_PinSetLow(QSPI_NCS_DEBUG.PinName);
    HAL_Delay(1);
    IO_PinSetHigh(QSPI_NCS_DEBUG.PinName);
    HAL_Delay(1);
*/
  } ;
  
  IO_PinInit((IO_Pin_t*)&QSPI_LED1);
  IO_PinInit((IO_Pin_t*)&QSPI_LED2);

  IO_PinInit((IO_Pin_t*)&QSPI_IO4);
  IO_PinInit((IO_Pin_t*)&QSPI_IO5);
  IO_PinInit((IO_Pin_t*)&QSPI_IO6);
  IO_PinInit((IO_Pin_t*)&QSPI_IO7);
  IO_PinInit((IO_Pin_t*)&QSPI_DQS);
  //IO_PinInit((IO_Pin_t*)&QSPI_NCLK);

  TimedLEDsInit();

  PushButtonInit(&UserButton);
  
  MorphoBootEvaluate();
  
  return 0;
}

void ospi_test(void);

// STMod+ Memory and I2C bus
I2C_SlaveDevice_t gM2SM_M24256D =       { &gI2C_M2SM, 0xA2, 2 }; // plug and play on STMod+
I2C_SlaveDevice_t gM2SM_M24256D_ID =    { &gI2C_M2SM, 0xB2, 2 }; // plug and play on STMod+
EEP_t M2SM_M24256D = { &gM2SM_M24256D, &gM2SM_M24256D_ID };

int32_t Board_Signal_Init(void) {
  
  ospi_test(); // This does test the memory

  return 0;
}

//#include "MX25LM51245G.h"

void MX25LM5145G_Test(void);

extern hal_xspi_handle_t/*XSPI_HandleTypeDef*/ hxspi1;
//#define hospi1 hxspi1

uint8_t Rcv[512] ={0};
uint8_t SR;

void ClearRcv(void);
void ClearRcv(void) {

  uint32_t index;
  for(index=0; index<512; index++)
    Rcv[index]= 0;
}


void ospi_test(void) {

void MX25LM5145G_Test(void);

  MX25LM5145G_Test();
  
}





#endif //#ifdef MB2095B_MCU