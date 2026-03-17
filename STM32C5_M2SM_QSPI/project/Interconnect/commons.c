/**
  ******************************************************************************
  * @file    commons.c (handy functions)
  * @author  A.Es and S.Ma
  * @brief   Iproved, Use of Debug cycle counter to get time elapsed and better than NOPs delay.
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

//#include "main.h"
#include "commons.h"

// NOPs method
void NOP_Init(void) {}

void NOPs(uint32_t loop) { // global
  while(loop--) asm("nop\n"); 
}

// Cycle counter method
volatile uint32_t *DWT_CYCCNT = (uint32_t *) 0xE0001004; // this is the pointer to the cycle counter

void CNT_Init(void)
{
  volatile uint32_t *DEMCR = (uint32_t *) 0xE000EDFC;  
  volatile uint32_t *LAR  = (uint32_t *) 0xE0001FB0;   // <-- added lock access register  
  volatile uint32_t *DWT_CONTROL = (uint32_t *) 0xE0001000;

  *DEMCR = *DEMCR | 0x01000000;     // enable trace
  *LAR = 0xC5ACCE55;                // <-- added unlock access to DWT (ITM, etc.)registers
  *DWT_CONTROL = *DWT_CONTROL | 1;  // enable DWT cycle counter
}

uint32_t CNT_GetTimeCy(void) 
{
  return *DWT_CYCCNT;
}  

int32_t CNT_Delay_cy(uint32_t cy) // pure uncalibrated delay. Keep it <2 msec prefferably as it is blocking
{
        uint32_t start = *DWT_CYCCNT;  // start get the number of instrucion executed since the start of the code
	while((*DWT_CYCCNT - start) < cy){} // we wait the number of cycle defined by lenght
        return(0);
}

int32_t CNT_Delay_us(uint32_t us) // compiler vendor, option, cache, interrupt nearly independent (vs NOPs method)
{
        uint32_t start = *DWT_CYCCNT;  // start get the number of instrucion executed since the start of the code
        uint32_t cy = us * SYS_CLK_MHZ; // here we assume single core use of this function
	while((*DWT_CYCCNT - start) < cy){} // we wait the number of cycle defined by lenght
        return(0);
}

int32_t CNT_cy2us_x10(uint32_t cy) { // 0.1 us unit for more precision in small numbers
  
  return ((cy*10)/SYS_CLK_MHZ); // rounded down
}

//---------------- now we choose the implementation

void MinDelay_us(uint32_t us) {
  
  CNT_Delay_us(us);
  //NOPs(us * SYS_CLK_MHZ / 2); // gross
}

void MinDelay_ms(uint32_t ms) { // this can be SW delay with non exact delay.
  
  while(ms--)
    MinDelay_us(1000);
}


// Given 2 points (x0,y0) and (x1,y1), and x as input, return the linear interpolation of y
// For example, scale a value as percentage.
int32_t Interpolate_i32 (int32_t x0, int32_t x1, int32_t y0, int32_t y1, int32_t x) { 
  int32_t dwQ;
  dwQ = ((y1-y0))*x+(x1*y0)-(x0*y1);	// overflow not checked yet
  dwQ = dwQ / (x1-x0);// we can also do roundings here
  
  return dwQ;
}

// copy memory block equivalent to memcpy()
void CopyFromToByteSize (void* src, const void* dst, uint32_t cnt) {
	uint8_t *d = (uint8_t*)dst;
	uint8_t *s = (uint8_t*)src;

	while(cnt--) {
          *d++ = *s++;
	}
}

// fill memory block with initial byte value, equivaletn to memset()
void FillByteToByteSize ( uint8_t ByteValue, const void* dst, uint32_t cnt) {
	uint8_t *d = (uint8_t*)dst;

	while(cnt--) {
          *d++ = ByteValue;
	}
}


// copy strings
void StringCopy (void* dst, const void* src, uint32_t cnt) {
	uint8_t *d = (uint8_t*)dst;
	const uint8_t *s = (const uint8_t*)src;

        while(cnt--) {
          *d = *s;
          if(*d == 0) break; // after copy the last null char.
          d++;s++;
	}
}


// Compare memory block
uint32_t BytesIdenticals (const void* dst, const void* src, uint32_t cnt) {	/* ZR:same, NZ:different */

  const uint8_t *d = (const uint8_t *)dst, *s = (const uint8_t *)src;

  if(cnt==0) TrapError();
  
  while(cnt--) {
    if(*d++ != *s++) return 0;
  }

  return 1;
}

// Compare strings
uint32_t StringsIdenticals (const void* dst, const void* src, uint32_t cnt) {	/* ZR:same, NZ:different */
  
	const uint8_t *d = (const uint8_t *)dst, *s = (const uint8_t *)src;

        if(cnt==0) TrapError();

        while(cnt--) {
		if( *d != *s ) return 0;
                if(*d==0) return 1;
                d++;s++;
	};

	return 1;
}

//=======================
// General application hooks to main

// These are flags set by systick when passing 5,10,50,100,1000 msec which main loop can use to pace tasks
// 1 msec Systick interrupt handler for Brisk application purpose
uint32_t App_1ms_Counter;
volatile uint8_t App_5ms_Flag, App_10ms_Flag, App_50ms_Flag, App_100ms_Flag, App_1sec_Flag;
uint32_t App_1sec_Counter;

void App_Init(void) {

  NOP_Init(); // configure NOP based delays
  CNT_Init(); // configure DBG_CYCCNT core function (not available on Cortex M0)

  Board_Init(); // initialize MCU GPIO and corresponding functional signals going onto the board
  
  //
  BoardDimTimedLED(1, BOARD_LED_OFF);
  BoardDimTimedLED(2, BOARD_LED_OFF);
  BoardDimTimedLED(3, BOARD_LED_OFF);
  BoardDimTimedLED(4, BOARD_LED_OFF);
  BoardDimTimedLED(5, BOARD_LED_OFF);  
  HAL_Delay(50);
  BoardDimTimedLED(1, BOARD_LED_ON);
  BoardDimTimedLED(2, BOARD_LED_ON);
  BoardDimTimedLED(3, BOARD_LED_ON);
  BoardDimTimedLED(4, BOARD_LED_ON);
  BoardDimTimedLED(5, BOARD_LED_ON);
  
  BoardBlinkTimedLED(1, 1000, 500, BOARD_LED_BLINK_FOREVER );
  BoardBlinkTimedLED(2, 500, 250, BOARD_LED_BLINK_FOREVER );
  BoardBlinkTimedLED(3, 250, 125, BOARD_LED_BLINK_FOREVER );

  BoardBlinkTimedLED(4, 500, 250, BOARD_LED_BLINK_FOREVER );
  BoardBlinkTimedLED(5, 250, 125, BOARD_LED_BLINK_FOREVER );
  
}

void App_Polling(void) { // hook from main() loop

//  int32_t value, value1, value2;
  
  if(App_5ms_Flag) { // 8 ms
    App_5ms_Flag = 0;
  }
  
  if(App_10ms_Flag) { // 16ms things to do each 10+ msec
    TimedLED_10msecTick(); // manage LED Blink function
    App_10ms_Flag = 0; // 10ms++ (relaxed)
  }
  
  if(App_50ms_Flag) { // 64ms things to do each 50+ msec
    // here we manage the initialization of the hot pluggable LCD 16x2 char with 5 way rock switch
    PushButtons_50ms();
    if(PushButtons[USER_BUTTON]->Pressed == 1) {
      NOPs(1); // breakpoint here when button is pressed
      PushButtons[USER_BUTTON]->Pressed = 0; // optional, if you don't, then the 50 msec counter can be used to implement repetition key when pressed continuously
    }
    if(PushButtons[USER_BUTTON]->Pressed_5sec == 1) {
      NOPs(1); // breakpoint here when button was constantly pressed for 5 seconds (HOTKEY)
      PushButtons[USER_BUTTON]->Pressed_5sec = 0;
    }

    if(PushButtons[BOOT_BUTTON]->Pressed == 1) {
      NOPs(1); // breakpoint here when button is pressed
      PushButtons[USER_BUTTON]->Pressed = 0;      
    }
    if(PushButtons[BOOT_BUTTON]->Pressed_5sec == 1) {
      NOPs(1); // breakpoint here when button was constantly pressed for 5 seconds (HOTKEY)
      PushButtons[USER_BUTTON]->Pressed_5sec = 0;      
    }
    
    App_50ms_Flag = 0; // 50ms++
  }
  
  if(App_100ms_Flag) { // things to do each 100 msec
    App_100ms_Flag = 0; // 100ms++
  }
  
  if(App_1sec_Flag) { // 1 second
    App_1sec_Flag = 0;
  }

}

void App_1ms_ISR(void);
void App_1ms_ISR(void) {

  App_1ms_Counter++;
  if((App_1ms_Counter % 8/*5*/)==0) { // optimisation for speed and size avoiding division on CortexM0
    App_5ms_Flag = 1;
    if((App_1ms_Counter % 16 /*10*/)==0) {
      App_10ms_Flag = 1;
      if((App_1ms_Counter % 64 /*50*/)==0) {
        App_50ms_Flag = 1;
        if((App_1ms_Counter % 128 /*100*/)==0) {
          App_100ms_Flag = 1;
          if((App_1ms_Counter % 1024 /*1000*/)==0) {
            App_1sec_Flag = 1;
            App_1sec_Counter++; 
          }
        }
      }
    }
  }
}



