/**
  ******************************************************************************
  * @file           : morpho_boot.h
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

#ifndef _MORPHO_BOOT_H_
#define _MORPHO_BOOT_H_

int32_t MorphoArePinsShort(PinName_t PinNameA, PinName_t PinNameB);
int32_t MorphoBootEvaluate(void);

#endif
