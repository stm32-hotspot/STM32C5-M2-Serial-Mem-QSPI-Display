/**
  ******************************************************************************
  * @file           : push_button.c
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

#include "commons.h"


int32_t PushButtonInit(Push_Button_t* Push_Button)
{
  // nothing to do here
  return 0;
}

int32_t PushButtonEvaluate(Push_Button_t* Push_Button);
int32_t PushButtonEvaluate(Push_Button_t* Push_Button)
{
  Push_Button->PreviousLevel = Push_Button->LatestLevel;
  Push_Button->LatestLevel = IO_PinGet(Push_Button->pPin->PinName);
    
  //-------------------  
  if(    (Push_Button->LatestLevel   == Push_Button->PressedLevel)
      && (Push_Button->PreviousLevel == Push_Button->LatestLevel) ) {
    Push_Button->PressedCount_50ms = min2(Push_Button->PressedCount_50ms + 1,200);
    if(Push_Button->PressedCount_50ms == 4)
      Push_Button->Pressed |= 1;
    else
      if(Push_Button->PressedCount_50ms == 100)
        Push_Button->Pressed_5sec = 1;
    
  }else{
    Push_Button->PressedCount_50ms = 0;
  }
  
  return 0;
}


int32_t PushButtons_50ms(void)
{
  for(int i=0; i<BUTTONS_COUNT; i++) {
    if(PushButtons[i] == 0) break; // end of string of elements
    PushButtonEvaluate(PushButtons[i]);
  }
  
  return 0;
}

