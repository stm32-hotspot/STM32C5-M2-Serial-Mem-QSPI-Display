/**
  ******************************************************************************
  * @file    LED.c (LED[s] manager)
  * @author  S.Ma
  * @brief   LED on/off/dimming with PWM using percentage / Blinking pulses mode.
  *          The dimming mode requires TIMER compare HW support, can be disabled at this level.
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

#include "main.h"
#include "commons.h"

// implements digital LED with ON/OFF, blinking (period programmable, nb of pulses or infinite), and if TIMER resources is used, DIMMING in % with duty cycle. (like SLEEP LED for laptops)

hal_tim_channel_t TIM_Signal2Channel(STM32_SignalName_t SignalName);
uint16_t* mx_timx_init_from_pin(IO_Pin_t* pPin);

void LEDsSetDutyCycle(uint8_t index, uint32_t duty);

const uint16_t PercentToDuty[] = { // Eye brightness is in log, while PWM duty is linear, here is the conversion table, assuming 100 percentage steps...
0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, // 25 <=> 25
26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, // 50 <=> 50
51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, // 73 <=> 73, end of linearity
//======
75, // 74
83, // 75
92, // 
102, // 
112, // 
124, // 
137, // 80
152, // 
167, // 
185, // 
205, // 
226, // 
250, // 
276, // 
305, // 
337, // 
373, // 90
412, // 
455, // 
503, // 
556, // 
615, // 
679, // 
751, // 
830, // 
917, // 
1000, // 100
};

//========== LED Definitions as Static Digital Output or Timer PWM based

// we also need to manage the timers.
// we need 100 log levels, so 1000 steps
// if dimming period is 1kHz, we run the timer at 1 MHz
// TIMER 3,4,16 are tied to LEDs

//============================
//  LED_t* pLED;
//  uint16_t Blink_Period_x10ms; // 123 = 1.23 second
//  uint16_t Blink_OffTime_x10ms; // 097 = 0.97 seconds will be off
//  uint16_t Blink_Countdown_x10ms; // this is the countdown from period down to zero. led is on until it reached the offtime.
//  uint8_t Blink_Countdown;
////  uint8_t Blink_CountdownCompleted;
//  uint8_t Dim_perc;
  
// Timed LED
extern TimedLED_t TimedLEDs[];
  
//=================================
static uint8_t BoardLEDsDisabled = 0; // enable bypassing this LED control SW module
void BoardTimedLED_Disable(void) { BoardLEDsDisabled=1;}
void BoardTimedLED_Enable(void) { BoardLEDsDisabled=0;}

void TimedLEDsInit(void) { // Initialize all LEDs as output

  // we assume all GPIO clock enabled have been done already
  // first, all LEDs are put as digital output low (off)
  IO_Pin_t * pLED;
  uint8_t index;

  for(index=1;index<LED_COUNT;index++) {
    pLED = TimedLEDs[index].pLED; // get handle to the pointed LED element
    if(pLED==0) continue; // missing LED //2025
//    IO_PinSetHigh((IO_Pin_t*)pLED->pPin->PinName);
    IO_PinInit(pLED);
    // if it has PWM option, enable the Timer for it
    if(pLED->Config.Mode == IO_SIGNAL) { // if alternate, activate and configure the peripherals.
      mx_timx_init_from_pin(pLED);
    };
  };
             
  TestLEDs();
}

void BoardDimLED(uint8_t index, int8_t percentage) {// a negative value will turn the LED OFF (toggling the sign is used for blinking implementation)

  IO_Pin_t * pLED;
  
  pLED = TimedLEDs[index].pLED; // get handle to the pointed LED element
  
  if(pLED==0) // LED does not exist // 2025
    return;

  if(TimedLEDs[index].InvertedLED) // May 2025
    percentage = 100 - percentage; // invert percentage as driving the LED maybe inverted
  
  if(pLED->Config.Mode == IO_SIGNAL) { // if alternate
    if(percentage>100) percentage = 100; // or TrapError, clip to max 100
    if(percentage<0) LEDsSetDutyCycle(index, PercentToDuty[0]); // 0 to 100 becomes 0 to 1000 as log, later use a lookup table
      else LEDsSetDutyCycle(index, PercentToDuty[percentage]); // 0 to 100 becomes 0 to 1000 as log, later use a lookup table
  }else{
    if(percentage<50){ // Turn LED OFF
      IO_PinSetHigh(pLED->PinName);
    }else{ // Turn LED ON
      IO_PinSetLow(pLED->PinName);
    };
  };
  
  //nov24 TimedLEDs[index].Dim_perc = percentage; // save the used percentage dimming value
}


void LEDsSetDutyCycle(uint8_t index, uint32_t duty) {
  
  IO_Pin_t * pLED = TimedLEDs[index].pLED; // get handle to the pointed LED element
  if(pLED==0) return; // LED does not exist //2025
  TIM_TypeDef* TIMx = (TIM_TypeDef*) PinSignal2PPP(pLED);  
  if(TIMx==0) TrapError();
  
//  hal_tim_oc_compare_unit_config_t oc_compare_unit_config;
//  oc_compare_unit_config.mode  = HAL_TIM_OC_PWM1;
//  oc_compare_unit_config.pulse = duty;

  hal_tim_oc_compare_unit_t hal_tim_oc_compare_unit = hal_tim_oc_channel_to_compare_unit(TIM_Signal2Channel(pLED->Config.Signal));
  
  LL_TIM_OC_SetCompareValue(TIMx, hal_tim_oc_compare_unit, duty);
}


void TimedLED_10msecTick(void) { // should be called from main loop. not timing critical.
  
  uint8_t index;
  TimedLED_t* pTimedLED;
  
  // coming here every 10msec 
  for(index=1;index<LED_COUNT;index++) {
    
    pTimedLED = &TimedLEDs[index];
    if(pTimedLED==0) continue; // LED does not exist //2025
    if(pTimedLED->Blink_Countdown_x10ms==0) continue; // if countdown is zero, do nothing
    // countdown is non zero. decrement it.
    pTimedLED->Blink_Countdown_x10ms--;
    if(pTimedLED->Blink_Countdown_x10ms==0) { // cycle completed
      if(pTimedLED->Blink_Countdown==0) continue; // no more blink pulse needed
      // blink pulse needed
      if(pTimedLED->Blink_Countdown!=BOARD_LED_BLINK_FOREVER) pTimedLED->Blink_Countdown--; // if not infinite blinking, countdown, another pulse to run
      if(pTimedLED->Blink_Countdown) pTimedLED->Blink_Countdown_x10ms = pTimedLED->Blink_Period_x10ms;
    };
    
    // update the LED on/off dimming (refresh every 10 msec in case of dynamic/ISR change or ESD glitch)
    if(pTimedLED->Blink_Countdown_x10ms<=pTimedLED->Blink_OffTime_x10ms) { // Set LED OFF
      BoardDimLED(index, 0);
    } else { // Set LED ON
      BoardDimLED(index, pTimedLED->Dim_perc);
    };
    
  }; // for
  
}

// now here is the function to set the parameters including timings
void BoardDimTimedLED(uint8_t index, int8_t percentage) { // static, blinking disabled
  
  if(BoardLEDsDisabled==1) return;
    
  TimedLED_t* pTimedLED = &TimedLEDs[index];
  if(pTimedLED==0) return; // LED does not exist //2025
  if(percentage>100) TrapError();
  pTimedLED->Blink_Countdown_x10ms = 0; // disable all blinking
  pTimedLED->Dim_perc = percentage;
  BoardDimLED(index, percentage);
}

// use this function AFTER setting the dimming. Subject to change.
void BoardBlinkTimedLED(uint8_t index, uint16_t Blink_Period_ms, uint16_t Blink_OffTime_ms, uint8_t Blink_Countdown ) {
  
  TimedLED_t* pTimedLED = &TimedLEDs[index];
  if(pTimedLED==0) return; // LED does not exist //2025
  if(BoardLEDsDisabled==1) return;
  
  if(Blink_OffTime_ms>Blink_Period_ms) TrapError();
  
  pTimedLED->Blink_OffTime_x10ms = (Blink_OffTime_ms)/10;
  pTimedLED->Blink_Countdown = Blink_Countdown;
  //pTimedLED->Dim_perc = pTimedLED->pLED->Dim_perc; // we backup the chosen dimming // nov24
  pTimedLED->Blink_Period_x10ms = (Blink_Period_ms)/10;
  pTimedLED->Blink_Countdown_x10ms = pTimedLED->Blink_Period_x10ms; // this will trigger the ISR handling of the LED
  
}


uint32_t gLED_TestCounter = 0;

void TestLEDs(void) {

    uint8_t i;
    uint32_t duty;
 // skip the test    
    
#if 1    
     for(i=1;i<LED_COUNT;i++, HAL_Delay(15))
        BoardDimTimedLED(i, BOARD_LED_OFF);
 
     for(i=1;i<LED_COUNT;i++, HAL_Delay(15))
        BoardDimTimedLED(i, BOARD_LED_ON);
      
      for(i=1;i<LED_COUNT;i++, HAL_Delay(15))
        BoardDimTimedLED(i, BOARD_LED_OFF);
do {     
      for(duty=0;duty<=100;duty++, HAL_Delay(10))
        for(i=1;i<LED_COUNT;i++)
          BoardDimTimedLED(i,duty);
      

        for(duty=0;duty<=100;duty++, HAL_Delay(10))
          for(i=1;i<LED_COUNT;i++)
            BoardDimTimedLED(i,100-duty);
} while(0);        

    return;
    
    if(gLED_TestCounter==0) {
    
      for(i=1;i<LED_COUNT;i++, HAL_Delay(15))
        BoardDimTimedLED(i, BOARD_LED_OFF);
     
    }else 
    if(gLED_TestCounter<3) {

      for(i=1;i<LED_COUNT;i++, HAL_Delay(15))
        BoardDimTimedLED(i, BOARD_LED_ON);
      
      for(i=1;i<LED_COUNT;i++, HAL_Delay(15))
        BoardDimTimedLED(i, BOARD_LED_OFF);

    }else 
    if(gLED_TestCounter<5) {

      // Dimmable option
      for(duty=0;duty<=100;duty++, HAL_Delay(5))
        for(i=1;i<LED_COUNT;i++)
          BoardDimTimedLED(i,duty);
      

        for(duty=0;duty<=100;duty++, HAL_Delay(5))
          for(i=1;i<LED_COUNT;i++)
            BoardDimTimedLED(i,100-duty);
          
    }/*else
    
    */
#endif    
}

// code experimental sur le Timer en mode output compare PWM

hal_tim_handle_t hTIMx;

uint16_t* mx_timx_init_from_pin(IO_Pin_t* pPin)
{
  TIM_TypeDef* TIMx = (TIM_TypeDef*) PinSignal2PPP(pPin);  
  
  if (HAL_TIM_Init(&hTIMx, (hal_tim_t) TIMx) != HAL_OK)
    while(1);
  
  //TIM_EnableClock(TIMx); included in HAL_TIM_INIT()

  /* Timer configuration to reach the output frequency at 512 Hz */
  hal_tim_config_t config;
  config.prescaler              = SYS_CLK_MHZ - 1;
  config.counter_mode           = HAL_TIM_COUNTER_UP;
  config.period                 = 1000;
//-  config.clock_division         = HAL_TIM_CLK_DIVISION_DIV1;
//-  config.clock_division2        = HAL_TIM_CLK_DIVISION2_DIV1;
  config.repetition_counter     = 0;
  config.clock_sel.clock_source = HAL_TIM_CLK_INTERNAL;
  if (HAL_TIM_SetConfig(&hTIMx, &config) != HAL_OK)
  {
    return NULL;
  }

  hal_tim_channel_t tim_channel = TIM_Signal2Channel(pPin->Config.Signal);
  
  // we need to convert signal name in channel name.
  hal_tim_oc_channel_config_t oc_config;

  oc_config.polarity       = HAL_TIM_OC_HIGH;
  oc_config.idle_state     = HAL_TIM_OC_IDLE_STATE_RESET;
  
  if (HAL_TIM_OC_SetConfigChannel(&hTIMx, tim_channel, &oc_config) != HAL_OK)
    return NULL;
    
  
//  if (HAL_TIM_OC_SetConfigChannel(&hTIMx, HAL_TIM_CHANNEL_1, &oc_config) != HAL_OK)
//    return NULL;
  hal_tim_oc_compare_unit_config_t oc_compare_unit_config;

  oc_compare_unit_config.mode  = HAL_TIM_OC_PWM1;
  oc_compare_unit_config.pulse = 500;
  
  hal_tim_oc_compare_unit_t hal_tim_oc_compare_unit = hal_tim_oc_channel_to_compare_unit(tim_channel);
  if (HAL_TIM_OC_SetConfigCompareUnit(&hTIMx, hal_tim_oc_compare_unit, &oc_compare_unit_config) != HAL_OK)
  {
    return NULL;
  }

  /* Update Event Management */
  if (HAL_TIM_SetUpdateSource(&hTIMx, HAL_TIM_UPDATE_REGULAR) != HAL_OK)
  {
    return NULL;
  }
  if (HAL_TIM_EnableUpdateGeneration(&hTIMx) != HAL_OK)
  {
    return NULL;
  }

  // Start the timer and output compare
  HAL_TIM_Start(&hTIMx);
  HAL_TIM_OC_StartChannel(&hTIMx, tim_channel);
  
  return 0; // uint16_t*
  //return &hTIMx;
}


//========== converting a signal name into channel name


typedef struct {
  STM32_SignalName_t SignalName;
  hal_tim_channel_t HAL_Channel;
} dbSignalName2TimerChannel_t;

dbSignalName2TimerChannel_t dbSignalName2TimerChannel[] = {
  {TIM12_CH1,      HAL_TIM_CHANNEL_1 },
  {TIM12_CH2,      HAL_TIM_CHANNEL_2 },
//  {TIM15_BKIN,     0 },
  {TIM15_CH1,      HAL_TIM_CHANNEL_1 },
//  {TIM15_CH1N,     0 },
  {TIM15_CH2,      HAL_TIM_CHANNEL_2 },
//  {TIM16_BKIN,     0 },
  {TIM16_CH1,      HAL_TIM_CHANNEL_1 },
//  {TIM16_CH1N,     0 },
//  {TIM17_BKIN,     0 },
  {TIM17_CH1,      HAL_TIM_CHANNEL_1 },
//  {TIM17_CH1N,     0 },
//  {TIM1_BKIN,      0 },
//  {TIM1_BKIN2,     0 },
  {TIM1_CH1,      HAL_TIM_CHANNEL_1 },
//  {TIM1_CH1N,      0 },
  {TIM1_CH2,      HAL_TIM_CHANNEL_2 },
//  {TIM1_CH2N,     0 },
  {TIM1_CH3,      HAL_TIM_CHANNEL_3 },
//  {TIM1_CH3N,     0 },
  {TIM1_CH4,      HAL_TIM_CHANNEL_4 },
//  {TIM1_CH4N,     0 },
//  {TIM1_ETR,      0 },
  {TIM2_CH1,      HAL_TIM_CHANNEL_1 },
  {TIM2_CH2,      HAL_TIM_CHANNEL_2 },
  {TIM2_CH3,      HAL_TIM_CHANNEL_3 },
  {TIM2_CH4,      HAL_TIM_CHANNEL_4 },
//  {TIM2_ETR,      0 },
  {TIM3_CH1,      HAL_TIM_CHANNEL_1 },
  {TIM3_CH2,      HAL_TIM_CHANNEL_2 },
  {TIM3_CH3,      HAL_TIM_CHANNEL_3 },
  {TIM3_CH4,      HAL_TIM_CHANNEL_4 },
//  {TIM3_ETR,      0 },
  {TIM4_CH1,      HAL_TIM_CHANNEL_1 },
  {TIM4_CH2,      HAL_TIM_CHANNEL_2 },
  {TIM4_CH3,      HAL_TIM_CHANNEL_3 },
  {TIM4_CH4,      HAL_TIM_CHANNEL_4 },
//  {TIM4_ETR,      0 },
  {TIM5_CH1,      HAL_TIM_CHANNEL_1 },
  {TIM5_CH2,      HAL_TIM_CHANNEL_2 },
  {TIM5_CH3,      HAL_TIM_CHANNEL_3 },
  {TIM5_CH4,      HAL_TIM_CHANNEL_4 },
//  {TIM5_ETR,      0 },
//  {TIM8_BKIN,     0 },
//  {TIM8_BKIN2,    0 },
  {TIM8_CH1,      HAL_TIM_CHANNEL_1 },
//  {TIM8_CH1N,     0 },
  {TIM8_CH2,      HAL_TIM_CHANNEL_2 },
//  {TIM8_CH2N,     0 },
  {TIM8_CH3,      HAL_TIM_CHANNEL_3 },
//  {TIM8_CH3N,     0 },
  {TIM8_CH4,      HAL_TIM_CHANNEL_4 },
//  {TIM8_CH4N,     0 },
//  {TIM8_ETR,      0 },
};

hal_tim_channel_t TIM_Signal2Channel(STM32_SignalName_t SignalName) {
  
  for(int i=0;i<countof(dbSignalName2TimerChannel);i++)    
    if(dbSignalName2TimerChannel[i].SignalName == SignalName)
      return dbSignalName2TimerChannel[i].HAL_Channel;
  
  while(1); // bug
  
}
