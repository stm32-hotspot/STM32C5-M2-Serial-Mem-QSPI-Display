
/**
  ******************************************************************************
  * @file           : morpho_boot.c
  * @brief          : Detect jumper presence on specific pins of morpho connector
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

#include "commons.h"

// With this code, placing properly jumper on specific morpho pins will enable different demos or configurations, without the need for PC with STLinkVCP, nor buttons, nor touchscreen displays
// We will assume there can be only 1 jumper placed for each connector, and we won't use the Arduino Uno connected signals for the jumper to preserve maximum demo flexibility

// Left morpho                Right morpho
// CN7_1 CN7_2                CN10_1  CN10_2
// CN7_3 CN7_4                I2C_SCL CN10_4
//..                          I2C_SDA CN10_6

/*
IO_Pin_t MORPHO_JumperPins[] = {
  
  { CN7_1, { .Mode = IO_INPUT, .Pull = IO_NOPULL } },
  { CN7_2, { .Mode = IO_INPUT, .Pull = IO_NOPULL } },
  { CN7_3, { .Mode = IO_INPUT, .Pull = IO_NOPULL } },
  { CN7_4, { .Mode = IO_INPUT, .Pull = IO_NOPULL } },
  { CN10_1, { .Mode = IO_INPUT, .Pull = IO_NOPULL } },
  { CN10_2, { .Mode = IO_INPUT, .Pull = IO_NOPULL } },
  { CN10_4, { .Mode = IO_INPUT, .Pull = IO_NOPULL } },
  { CN10_6, { .Mode = IO_INPUT, .Pull = IO_NOPULL } },
  
};
*/

int32_t MorphoArePinsShort(PinName_t PinNameA, PinName_t PinNameB) {
  
  IO_Pin_t PinA = { PinNameA, { .Mode = IO_INPUT, .Pull = IO_NOPULL } };
  IO_Pin_t PinB = { PinNameB, { .Mode = IO_INPUT, .Pull = IO_NOPULL } };
  
  int32_t levelA, levelB;
  
  PinA.Config.Pull = IO_PULLUP;
  PinB.Config.Pull = IO_PULLDOWN; // polarize the pin if floating and toggling like mad
  IO_PinInit(&PinA);
  IO_PinInit(&PinB);
  MinDelay_ms(1);
  PinB.Config.Pull = IO_NOPULL;  
  IO_PinInit(&PinB);
  MinDelay_ms(1);
  levelA = IO_PinGet(PinA.PinName);
  levelB = IO_PinGet(PinB.PinName);
  if((levelA != 1) || (levelB !=1))
    return 0;
  
  PinA.Config.Pull = IO_PULLDOWN;
  PinB.Config.Pull = IO_PULLUP;
  IO_PinInit(&PinA);
  IO_PinInit(&PinB);
  MinDelay_ms(1);
  PinB.Config.Pull = IO_NOPULL;  
  IO_PinInit(&PinB);
  MinDelay_ms(1);

  levelA = IO_PinGet(PinA.PinName);
  levelB = IO_PinGet(PinB.PinName);
  if((levelA != 0) || (levelB !=0))
    return 0;
  
  return 1;
}

int32_t MorphoBootInit(void);
int32_t MorphoBootInit(void) {
  
  return 0;
}


int32_t MorphoBootEvaluate(void) {

  int32_t result = 0;
  if(MorphoArePinsShort(CN7_1, CN7_2)) {
    NOPs(1);
    result |= 0x01;
  };

  if(MorphoArePinsShort(CN7_2, CN7_4)) {
    NOPs(1);
    result |= 0x02;
  };

  if(MorphoArePinsShort(CN7_3, CN7_4)) {
    NOPs(1);
    result |= 0x04;
  };

  if(MorphoArePinsShort(CN7_1, CN7_3)) {
    NOPs(1);
    result |= 0x08;
  };

  NOPs(1);
  return result;
}
