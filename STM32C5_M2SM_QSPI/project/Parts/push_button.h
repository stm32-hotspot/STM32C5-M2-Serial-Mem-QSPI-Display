/**
  ******************************************************************************
  * @file           : push_button.h
  * @brief          : Regular intervall button polling, debounce, touch, hot key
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

#ifndef _PUSH_BUTTON_H_
#define _PUSH_BUTTON_H_

typedef struct {
  IO_Pin_t* pPin;       // which pin matches the button (high level when unpressed)
  uint8_t PreviousLevel; // the button status last time we periodically scanned it
  uint8_t LatestLevel; // the status we just scanned now
  uint8_t PressedLevel; // level when key is pressed
  char /*int32_t*/ Pressed; // flag
  char /*int32_t*/ Pressed_5sec; // flag
  int32_t PressedCount_50ms; // how long the button has been pressed in 50 msec periods elapsed
} Push_Button_t;


typedef enum {
  USER_BUTTON,
  BOOT_BUTTON,
  BUTTONS_COUNT
} ButtonName_t; // optional, the button array size can vary as long as last element is 0 (similar to string method)

int32_t PushButtonInit(Push_Button_t* Push_Button);

int32_t PushButtons_50ms(void);
#endif
