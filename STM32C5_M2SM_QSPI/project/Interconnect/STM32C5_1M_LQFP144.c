// STM32C5_1M_LQFP144

/* Copyright (c) 2026 STMicroelectronics.
   All rights reserved.
   This software is licensed under terms SLA0044 that can be found in the LICENSE file
   in the root directory of this software component or online at www.st.com/SLA0044 .
*/ 
#include "main.h" // or any header file which defines uint32_t 
#include "STM32C5_1M_LQFP144.h" // position of this header file to be tuned
#include "io_pin.h" // position of this header to be tuned

#define OSC32 0
#define OSC 0
#define PVD 0
#define I2S1 0
#define I2S2 0
#define I2S3 0
#define I2S4 0
#define ETH1 0 // modify for the right ETH(1,2,3) peripheral name
#define USB 0 // modify for the right USB peripheral name


// This table can be simplified knowing the HW implementation
const DS_Pin_t DS_Pins[] = { 
{ PE_2 , (uint32_t) 0               , TRACECLK                , 0    }, /* AF Nb */ 
{ PE_2 , (uint32_t) XSPI1           , XSPI1_IO2               , 9    }, /* AF Nb */ 
{ PE_2 , (uint32_t) ETH1            , ETH1_MII_TXD3           , 10   }, /* AF Nb */ 
{ PE_2 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_2 , (uint32_t) I2S3            , I2S3_CK                 , 5    }, /* AF Nb */ 
{ PE_2 , (uint32_t) LPTIM1          , LPTIM1_IN2              , 1    }, /* AF Nb */ 
{ PE_2 , (uint32_t) SPI3            , SPI3_SCK                , 5    }, /* AF Nb */ 
{ PE_3 , (uint32_t) TIM15           , TIM15_BKIN              , 4    }, /* AF Nb */ 
{ PE_3 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_3 , (uint32_t) 0               , TRACED0                 , 0    }, /* AF Nb */ 
{ PE_3 , (uint32_t) USART1          , USART1_RX               , 7    }, /* AF Nb */ 
{ PE_4 , (uint32_t) USART1          , USART1_TX               , 7    }, /* AF Nb */ 
{ PE_4 , (uint32_t) SPI3            , SPI3_NSS                , 5    }, /* AF Nb */ 
{ PE_4 , (uint32_t) 0               , TRACED1                 , 0    }, /* AF Nb */ 
{ PE_4 , (uint32_t) ETH1            , ETH1_MII_RXD0           , 10   }, /* AF Nb */ 
{ PE_4 , (uint32_t) I2S3            , I2S3_WS                 , 5    }, /* AF Nb */ 
{ PE_4 , (uint32_t) ETH1            , ETH1_RMII_RXD0          , 10   }, /* AF Nb */ 
{ PE_4 , (uint32_t) TIM15           , TIM15_CH1N              , 4    }, /* AF Nb */ 
{ PE_4 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_5 , (uint32_t) TIM15           , TIM15_CH1               , 4    }, /* AF Nb */ 
{ PE_5 , (uint32_t) I2S3            , I2S3_SDI                , 5    }, /* AF Nb */ 
{ PE_5 , (uint32_t) ETH1            , ETH1_RMII_RXD1          , 10   }, /* AF Nb */ 
{ PE_5 , (uint32_t) 0               , TRACED2                 , 0    }, /* AF Nb */ 
{ PE_5 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_5 , (uint32_t) SPI3            , SPI3_MISO               , 5    }, /* AF Nb */ 
{ PE_5 , (uint32_t) USART1          , USART1_CK               , 7    }, /* AF Nb */ 
{ PE_5 , (uint32_t) ETH1            , ETH1_MII_RXD1           , 10   }, /* AF Nb */ 
{ PE_6 , (uint32_t) USART1          , USART1_CTS              , 7    }, /* AF Nb */ 
{ PE_6 , (uint32_t) 0               , TRACED3                 , 0    }, /* AF Nb */ 
{ PE_6 , (uint32_t) TIM15           , TIM15_CH2               , 4    }, /* AF Nb */ 
{ PE_6 , (uint32_t) I2S3            , I2S3_SDO                , 5    }, /* AF Nb */ 
{ PE_6 , (uint32_t) 0               , WKUP3                   , -1   }, /* AF Nb */ 
{ PE_6 , (uint32_t) SPI3            , SPI3_MOSI               , 5    }, /* AF Nb */ 
{ PE_6 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_6 , (uint32_t) USART1          , USART1_NSS              , 7    }, /* AF Nb */ 
{ PE_6 , (uint32_t) TIM1            , TIM1_BKIN2              , 1    }, /* AF Nb */ 
{ PH_15, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PH_15, (uint32_t) USART1          , USART1_RTS              , 7    }, /* AF Nb */ 
{ PC_13, (uint32_t) TAMP            , TAMP_IN1                , -1   }, /* AF Nb */ 
{ PC_13, (uint32_t) FDCAN1          , FDCAN1_TX               , 9    }, /* AF Nb */ 
{ PC_13, (uint32_t) 0               , WKUP4                   , -1   }, /* AF Nb */ 
{ PC_13, (uint32_t) RTC             , RTC_OUT1                , -1   }, /* AF Nb */ 
{ PC_13, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_13, (uint32_t) RTC             , RTC_TS                  , -1   }, /* AF Nb */ 
{ PC_14, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_14, (uint32_t) OSC32           , OSC32_IN                , -1   }, /* AF Nb */ 
{ PC_14, (uint32_t) FDCAN1          , FDCAN1_RX               , 9    }, /* AF Nb */ 
{ PC_14, (uint32_t) TIM12           , TIM12_CH1               , 2    }, /* AF Nb */ 
{ PC_15, (uint32_t) TIM12           , TIM12_CH2               , 2    }, /* AF Nb */ 
{ PC_15, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_15, (uint32_t) OSC32           , OSC32_OUT               , -1   }, /* AF Nb */ 
{ PF_0 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_0 , (uint32_t) I2C2            , I2C2_SDA                , 4    }, /* AF Nb */ 
{ PF_1 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_1 , (uint32_t) I2C2            , I2C2_SCL                , 4    }, /* AF Nb */ 
{ PF_2 , (uint32_t) I2C2            , I2C2_SMBA               , 4    }, /* AF Nb */ 
{ PF_2 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_3 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_4 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_5 , (uint32_t) I3C1            , I3C1_SCL                , 5    }, /* AF Nb */ 
{ PF_5 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_6 , (uint32_t) UART7           , UART7_RX                , 7    }, /* AF Nb */ 
{ PF_6 , (uint32_t) XSPI1           , XSPI1_IO3               , 11   }, /* AF Nb */ 
{ PF_6 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_6 , (uint32_t) TIM16           , TIM16_CH1               , 10   }, /* AF Nb */ 
{ PF_7 , (uint32_t) TIM17           , TIM17_CH1               , 1    }, /* AF Nb */ 
{ PF_7 , (uint32_t) XSPI1           , XSPI1_IO2               , 11   }, /* AF Nb */ 
{ PF_7 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_7 , (uint32_t) UART7           , UART7_TX                , 7    }, /* AF Nb */ 
{ PF_8 , (uint32_t) XSPI1           , XSPI1_IO1               , 11   }, /* AF Nb */ 
{ PF_8 , (uint32_t) UART7           , UART7_RTS               , 7    }, /* AF Nb */ 
{ PF_8 , (uint32_t) TIM16           , TIM16_CH1N              , 10   }, /* AF Nb */ 
{ PF_8 , (uint32_t) ETH1            , ETH1_MII_TX_ER          , 13   }, /* AF Nb */ 
{ PF_8 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_9 , (uint32_t) ETH1            , ETH1_MDC                , 10   }, /* AF Nb */ 
{ PF_9 , (uint32_t) TIM17           , TIM17_CH1N              , 1    }, /* AF Nb */ 
{ PF_9 , (uint32_t) UART7           , UART7_CTS               , 7    }, /* AF Nb */ 
{ PF_9 , (uint32_t) XSPI1           , XSPI1_IO0               , 11   }, /* AF Nb */ 
{ PF_9 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_10, (uint32_t) XSPI1           , XSPI1_CLK               , 9    }, /* AF Nb */ 
{ PF_10, (uint32_t) TIM16           , TIM16_BKIN              , 10   }, /* AF Nb */ 
{ PF_10, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PH_0 , (uint32_t) OSC             , OSC_IN                  , -1   }, /* AF Nb */ 
{ PH_0 , (uint32_t) I2C1            , I2C1_SDA                , 4    }, /* AF Nb */ 
{ PH_0 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PH_1 , (uint32_t) I2C1            , I2C1_SCL                , 4    }, /* AF Nb */ 
{ PH_1 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PH_1 , (uint32_t) OSC             , OSC_OUT                 , -1   }, /* AF Nb */ 
{ PC_0 , (uint32_t) XSPI1           , XSPI1_IO7               , 11   }, /* AF Nb */ 
{ PC_0 , (uint32_t) ADC1            , ADC1_IN8                , 8   }, /* Analog Channel Nb */ 
{ PC_0 , (uint32_t) TIM16           , TIM16_BKIN              , 10   }, /* AF Nb */ 
{ PC_0 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_0 , (uint32_t) SPI2            , SPI2_RDY                , 7    }, /* AF Nb */ 
{ PC_1 , (uint32_t) SPI2            , SPI2_MOSI               , 5    }, /* AF Nb */ 
{ PC_1 , (uint32_t) 0               , TRACED0                 , 0    }, /* AF Nb */ 
{ PC_1 , (uint32_t) ETH1            , ETH1_MDC                , 10   }, /* AF Nb */ 
{ PC_1 , (uint32_t) I2S2            , I2S2_SDO                , 5    }, /* AF Nb */ 
{ PC_1 , (uint32_t) ADC2            , ADC2_IN9                , 9   }, /* Analog Channel Nb */ 
{ PC_1 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_1 , (uint32_t) TAMP            , TAMP_IN2                , -1   }, /* AF Nb */ 
{ PC_1 , (uint32_t) 0               , WKUP6                   , -1   }, /* AF Nb */ 
{ PC_1 , (uint32_t) XSPI1           , XSPI1_IO6               , 11   }, /* AF Nb */ 
{ PC_1 , (uint32_t) XSPI1           , XSPI1_IO4               , 9    }, /* AF Nb */ 
{ PC_1 , (uint32_t) ADC1            , ADC1_IN9                , 9   }, /* Analog Channel Nb */ 
{ PC_2 , (uint32_t) I2S2            , I2S2_SDI                , 5    }, /* AF Nb */ 
{ PC_2 , (uint32_t) XSPI1           , XSPI1_IO2               , 9    }, /* AF Nb */ 
{ PC_2 , (uint32_t) ADC2            , ADC2_IN10               , 10  }, /* Analog Channel Nb */ 
{ PC_2 , (uint32_t) TIM4            , TIM4_CH4                , 2    }, /* AF Nb */ 
{ PC_2 , (uint32_t) ETH1            , ETH1_MII_TXD2           , 10   }, /* AF Nb */ 
{ PC_2 , (uint32_t) ADC1            , ADC1_IN10               , 10  }, /* Analog Channel Nb */ 
{ PC_2 , (uint32_t) PWR             , PWR_CSLEEP              , 0    }, /* AF Nb */ 
{ PC_2 , (uint32_t) SPI2            , SPI2_MISO               , 5    }, /* AF Nb */ 
{ PC_2 , (uint32_t) TIM17           , TIM17_CH1               , 1    }, /* AF Nb */ 
{ PC_2 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_2 , (uint32_t) XSPI1           , XSPI1_IO5               , 11   }, /* AF Nb */ 
{ PC_3 , (uint32_t) SPI2            , SPI2_MOSI               , 5    }, /* AF Nb */ 
{ PC_3 , (uint32_t) I2S2            , I2S2_SDO                , 5    }, /* AF Nb */ 
{ PC_3 , (uint32_t) ADC1            , ADC1_IN11               , 11  }, /* Analog Channel Nb */ 
{ PC_3 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_3 , (uint32_t) XSPI1           , XSPI1_IO4               , 11   }, /* AF Nb */ 
{ PC_3 , (uint32_t) PWR             , PWR_CSTOP               , 0    }, /* AF Nb */ 
{ PC_3 , (uint32_t) XSPI1           , XSPI1_IO0               , 9    }, /* AF Nb */ 
{ PC_3 , (uint32_t) XSPI1           , XSPI1_IO6               , 7    }, /* AF Nb */ 
{ PC_3 , (uint32_t) ADC2            , ADC2_IN11               , 11  }, /* Analog Channel Nb */ 
{ PC_3 , (uint32_t) LPUART1         , LPUART1_TX              , 3    }, /* AF Nb */ 
{ PC_3 , (uint32_t) ETH1            , ETH1_MII_TX_CLK         , 10   }, /* AF Nb */ 
{ PH_4 , (uint32_t) ADC3            , ADC3_IN12               , 12  }, /* Analog Channel Nb */ 
{ PH_4 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PH_4 , (uint32_t) ADC2            , ADC2_IN12               , 12  }, /* Analog Channel Nb */ 
{ PH_5 , (uint32_t) ADC2            , ADC2_IN13               , 13  }, /* Analog Channel Nb */ 
{ PH_5 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PH_5 , (uint32_t) ADC3            , ADC3_IN13               , 13  }, /* Analog Channel Nb */ 
{ PA_0 , (uint32_t) TIM2            , TIM2_ETR                , 14   }, /* AF Nb */ 
{ PA_0 , (uint32_t) ADC1            , ADC1_IN0                , 0   }, /* Analog Channel Nb */ 
{ PA_0 , (uint32_t) SPI2            , SPI2_NSS                , 9    }, /* AF Nb */ 
{ PA_0 , (uint32_t) TAMP            , TAMP_IN2                , -1   }, /* AF Nb */ 
{ PA_0 , (uint32_t) TIM5            , TIM5_CH1                , 2    }, /* AF Nb */ 
{ PA_0 , (uint32_t) SPI3            , SPI3_RDY                , 6    }, /* AF Nb */ 
{ PA_0 , (uint32_t) TIM2            , TIM2_CH1                , 1    }, /* AF Nb */ 
{ PA_0 , (uint32_t) TIM15           , TIM15_BKIN              , 4    }, /* AF Nb */ 
{ PA_0 , (uint32_t) I2S2            , I2S2_WS                 , 9    }, /* AF Nb */ 
{ PA_0 , (uint32_t) XSPI1           , XSPI1_IO3               , 11   }, /* AF Nb */ 
{ PA_0 , (uint32_t) TIM8            , TIM8_ETR                , 3    }, /* AF Nb */ 
{ PA_0 , (uint32_t) USART2          , USART2_CTS              , 7    }, /* AF Nb */ 
{ PA_0 , (uint32_t) ETH1            , ETH1_MII_CRS            , 10   }, /* AF Nb */ 
{ PA_0 , (uint32_t) 0               , WKUP1                   , -1   }, /* AF Nb */ 
{ PA_0 , (uint32_t) USART2          , USART2_NSS              , 7    }, /* AF Nb */ 
{ PA_0 , (uint32_t) COMP1           , COMP1_INP1              , -1   }, /* AF Nb */ 
{ PA_0 , (uint32_t) ADC2            , ADC2_IN0                , 0   }, /* Analog Channel Nb */ 
{ PA_0 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_0 , (uint32_t) SPI2            , SPI2_RDY                , 5    }, /* AF Nb */ 
{ PA_0 , (uint32_t) UART4           , UART4_TX                , 8    }, /* AF Nb */ 
{ PA_1 , (uint32_t) ADC1            , ADC1_IN1                , 1   }, /* Analog Channel Nb */ 
{ PA_1 , (uint32_t) LPTIM1          , LPTIM1_IN1              , 5    }, /* AF Nb */ 
{ PA_1 , (uint32_t) ADC2            , ADC2_IN1                , 1   }, /* Analog Channel Nb */ 
{ PA_1 , (uint32_t) TAMP            , TAMP_IN3                , -1   }, /* AF Nb */ 
{ PA_1 , (uint32_t) XSPI1           , XSPI1_IO3               , 9    }, /* AF Nb */ 
{ PA_1 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_1 , (uint32_t) TIM2            , TIM2_CH2                , 1    }, /* AF Nb */ 
{ PA_1 , (uint32_t) ETH1            , ETH1_MII_RX_CLK         , 10   }, /* AF Nb */ 
{ PA_1 , (uint32_t) XSPI1           , XSPI1_DQS               , 11   }, /* AF Nb */ 
{ PA_1 , (uint32_t) TIM15           , TIM15_CH1N              , 4    }, /* AF Nb */ 
{ PA_1 , (uint32_t) USART2          , USART2_RTS              , 7    }, /* AF Nb */ 
{ PA_1 , (uint32_t) TIM5            , TIM5_CH2                , 2    }, /* AF Nb */ 
{ PA_1 , (uint32_t) ETH1            , ETH1_RMII_REF_CLK       , 10   }, /* AF Nb */ 
{ PA_1 , (uint32_t) TIM8            , TIM8_BKIN               , 3    }, /* AF Nb */ 
{ PA_1 , (uint32_t) UART4           , UART4_RX                , 8    }, /* AF Nb */ 
{ PA_2 , (uint32_t) LPUART1         , LPUART1_RX              , 3    }, /* AF Nb */ 
{ PA_2 , (uint32_t) XSPI1           , XSPI1_NCLK              , 11   }, /* AF Nb */ 
{ PA_2 , (uint32_t) TAMP            , TAMP_IN3                , -1   }, /* AF Nb */ 
{ PA_2 , (uint32_t) TIM15           , TIM15_CH1               , 4    }, /* AF Nb */ 
{ PA_2 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_2 , (uint32_t) LPTIM1          , LPTIM1_IN2              , 5    }, /* AF Nb */ 
{ PA_2 , (uint32_t) ADC1            , ADC1_IN2                , 2   }, /* Analog Channel Nb */ 
{ PA_2 , (uint32_t) ADC2            , ADC2_IN2                , 2   }, /* Analog Channel Nb */ 
{ PA_2 , (uint32_t) USART2          , USART2_TX               , 7    }, /* AF Nb */ 
{ PA_2 , (uint32_t) TIM5            , TIM5_CH3                , 2    }, /* AF Nb */ 
{ PA_2 , (uint32_t) ETH1            , ETH1_MDIO               , 10   }, /* AF Nb */ 
{ PA_2 , (uint32_t) TIM2            , TIM2_CH3                , 1    }, /* AF Nb */ 
{ PA_2 , (uint32_t) 0               , WKUP2                   , -1   }, /* AF Nb */ 
{ PA_3 , (uint32_t) XSPI1           , XSPI1_CLK               , 11   }, /* AF Nb */ 
{ PA_3 , (uint32_t) USART2          , USART2_RX               , 7    }, /* AF Nb */ 
{ PA_3 , (uint32_t) ADC2            , ADC2_IN3                , 3   }, /* Analog Channel Nb */ 
{ PA_3 , (uint32_t) TIM15           , TIM15_CH2               , 4    }, /* AF Nb */ 
{ PA_3 , (uint32_t) ETH1            , ETH1_MII_COL            , 10   }, /* AF Nb */ 
{ PA_3 , (uint32_t) SPI2            , SPI2_NSS                , 5    }, /* AF Nb */ 
{ PA_3 , (uint32_t) ADC1            , ADC1_IN3                , 3   }, /* Analog Channel Nb */ 
{ PA_3 , (uint32_t) COMP1           , COMP1_OUT               , 14   }, /* AF Nb */ 
{ PA_3 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_3 , (uint32_t) I2S3            , I2S3_SDO                , 6    }, /* AF Nb */ 
{ PA_3 , (uint32_t) I2S2            , I2S2_WS                 , 5    }, /* AF Nb */ 
{ PA_3 , (uint32_t) TIM5            , TIM5_CH4                , 8    }, /* AF Nb */ 
{ PA_3 , (uint32_t) TIM3            , TIM3_CH3                , 2    }, /* AF Nb */ 
{ PA_3 , (uint32_t) TIM2            , TIM2_CH4                , 1    }, /* AF Nb */ 
{ PA_3 , (uint32_t) SPI3            , SPI3_MOSI               , 6    }, /* AF Nb */ 
{ PA_3 , (uint32_t) LPUART1         , LPUART1_TX              , 3    }, /* AF Nb */ 
{ PA_4 , (uint32_t) DAC1            , DAC1_OUT1               , -1   }, /* AF Nb */ 
{ PA_4 , (uint32_t) ADC1            , ADC1_IN4                , 4   }, /* Analog Channel Nb */ 
{ PA_4 , (uint32_t) SPI3            , SPI3_NSS                , 6    }, /* AF Nb */ 
{ PA_4 , (uint32_t) I2S3            , I2S3_WS                 , 6    }, /* AF Nb */ 
{ PA_4 , (uint32_t) TIM5            , TIM5_ETR                , 8    }, /* AF Nb */ 
{ PA_4 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_4 , (uint32_t) I2S1            , I2S1_WS                 , 5    }, /* AF Nb */ 
{ PA_4 , (uint32_t) I2S3            , I2S3_SDO                , 4    }, /* AF Nb */ 
{ PA_4 , (uint32_t) SPI1            , SPI1_NSS                , 5    }, /* AF Nb */ 
{ PA_4 , (uint32_t) SPI3            , SPI3_MOSI               , 4    }, /* AF Nb */ 
{ PA_4 , (uint32_t) TIM3            , TIM3_CH4                , 2    }, /* AF Nb */ 
{ PA_4 , (uint32_t) USART2          , USART2_CK               , 7    }, /* AF Nb */ 
{ PA_5 , (uint32_t) SPI1            , SPI1_SCK                , 5    }, /* AF Nb */ 
{ PA_5 , (uint32_t) TIM1            , TIM1_CH3                , 2    }, /* AF Nb */ 
{ PA_5 , (uint32_t) COMP1           , COMP1_INM3              , -1   }, /* AF Nb */ 
{ PA_5 , (uint32_t) SPI2            , SPI2_SCK                , 6    }, /* AF Nb */ 
{ PA_5 , (uint32_t) USART1          , USART1_CTS              , 7    }, /* AF Nb */ 
{ PA_5 , (uint32_t) XSPI1           , XSPI1_NCS1              , 11   }, /* AF Nb */ 
{ PA_5 , (uint32_t) ADC1            , ADC1_IN5                , 5   }, /* Analog Channel Nb */ 
{ PA_5 , (uint32_t) ETH1            , ETH1_RMII_TX_EN         , 10   }, /* AF Nb */ 
{ PA_5 , (uint32_t) TIM2            , TIM2_ETR                , 14   }, /* AF Nb */ 
{ PA_5 , (uint32_t) TIM2            , TIM2_CH1                , 1    }, /* AF Nb */ 
{ PA_5 , (uint32_t) I2S2            , I2S2_CK                 , 6    }, /* AF Nb */ 
{ PA_5 , (uint32_t) ETH1            , ETH1_MII_TX_EN          , 10   }, /* AF Nb */ 
{ PA_5 , (uint32_t) TIM8            , TIM8_CH1N               , 3    }, /* AF Nb */ 
{ PA_5 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_5 , (uint32_t) XSPI1           , XSPI1_IO1               , 9    }, /* AF Nb */ 
{ PA_5 , (uint32_t) USART1          , USART1_NSS              , 7    }, /* AF Nb */ 
{ PA_5 , (uint32_t) I2S1            , I2S1_CK                 , 5    }, /* AF Nb */ 
{ PA_6 , (uint32_t) USART1          , USART1_TX               , 7    }, /* AF Nb */ 
{ PA_6 , (uint32_t) SPI1            , SPI1_MISO               , 5    }, /* AF Nb */ 
{ PA_6 , (uint32_t) LPUART1         , LPUART1_RTS             , 8    }, /* AF Nb */ 
{ PA_6 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_6 , (uint32_t) TIM1            , TIM1_BKIN               , 1    }, /* AF Nb */ 
{ PA_6 , (uint32_t) TIM3            , TIM3_CH1                , 2    }, /* AF Nb */ 
{ PA_6 , (uint32_t) XSPI1           , XSPI1_IO3               , 9    }, /* AF Nb */ 
{ PA_6 , (uint32_t) I2S1            , I2S1_SDI                , 5    }, /* AF Nb */ 
{ PA_6 , (uint32_t) ADC1            , ADC1_IN6                , 6   }, /* Analog Channel Nb */ 
{ PA_6 , (uint32_t) TIM8            , TIM8_BKIN               , 3    }, /* AF Nb */ 
{ PA_7 , (uint32_t) ETH1            , ETH1_RMII_CRS_DV        , 10   }, /* AF Nb */ 
{ PA_7 , (uint32_t) I2S1            , I2S1_SDO                , 5    }, /* AF Nb */ 
{ PA_7 , (uint32_t) I2S2            , I2S2_SDI                , 6    }, /* AF Nb */ 
{ PA_7 , (uint32_t) XSPI1           , XSPI1_IO2               , 11   }, /* AF Nb */ 
{ PA_7 , (uint32_t) TIM15           , TIM15_CH1               , 4    }, /* AF Nb */ 
{ PA_7 , (uint32_t) ETH1            , ETH1_MII_RX_DV          , 10   }, /* AF Nb */ 
{ PA_7 , (uint32_t) TIM8            , TIM8_CH1N               , 3    }, /* AF Nb */ 
{ PA_7 , (uint32_t) ADC1            , ADC1_IN7                , 7   }, /* Analog Channel Nb */ 
{ PA_7 , (uint32_t) SPI1            , SPI1_MOSI               , 5    }, /* AF Nb */ 
{ PA_7 , (uint32_t) TIM1            , TIM1_CH1N               , 1    }, /* AF Nb */ 
{ PA_7 , (uint32_t) SPI2            , SPI2_MISO               , 6    }, /* AF Nb */ 
{ PA_7 , (uint32_t) LPUART1         , LPUART1_CTS             , 8    }, /* AF Nb */ 
{ PA_7 , (uint32_t) TIM3            , TIM3_CH2                , 2    }, /* AF Nb */ 
{ PA_7 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_7 , (uint32_t) USART1          , USART1_RX               , 7    }, /* AF Nb */ 
{ PC_4 , (uint32_t) COMP1           , COMP1_INM1              , -1   }, /* AF Nb */ 
{ PC_4 , (uint32_t) TIM16           , TIM16_CH1               , 10   }, /* AF Nb */ 
{ PC_4 , (uint32_t) ETH1            , ETH1_MII_RXD0           , 12   }, /* AF Nb */ 
{ PC_4 , (uint32_t) ADC2            , ADC2_IN4                , 4   }, /* Analog Channel Nb */ 
{ PC_4 , (uint32_t) ETH1            , ETH1_RMII_RXD0          , 12   }, /* AF Nb */ 
{ PC_4 , (uint32_t) USART3          , USART3_RX               , 7    }, /* AF Nb */ 
{ PC_4 , (uint32_t) TIM2            , TIM2_CH4                , 1    }, /* AF Nb */ 
{ PC_4 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_4 , (uint32_t) I2S1            , I2S1_MCK                , 5    }, /* AF Nb */ 
{ PC_4 , (uint32_t) TIM8            , TIM8_BKIN               , 3    }, /* AF Nb */ 
{ PC_5 , (uint32_t) ADC2            , ADC2_IN5                , 5   }, /* Analog Channel Nb */ 
{ PC_5 , (uint32_t) TIM16           , TIM16_CH1N              , 10   }, /* AF Nb */ 
{ PC_5 , (uint32_t) TIM1            , TIM1_CH4N               , 1    }, /* AF Nb */ 
{ PC_5 , (uint32_t) COMP1           , COMP1_OUT               , 14   }, /* AF Nb */ 
{ PC_5 , (uint32_t) ETH1            , ETH1_RMII_RXD1          , 13   }, /* AF Nb */ 
{ PC_5 , (uint32_t) TIM8            , TIM8_BKIN2              , 3    }, /* AF Nb */ 
{ PC_5 , (uint32_t) XSPI1           , XSPI1_DQS               , 11   }, /* AF Nb */ 
{ PC_5 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_5 , (uint32_t) ETH1            , ETH1_MII_RXD1           , 13   }, /* AF Nb */ 
{ PB_0 , (uint32_t) ADC3            , ADC3_IN0                , 0   }, /* Analog Channel Nb */ 
{ PB_0 , (uint32_t) ETH1            , ETH1_MII_RXD2           , 10   }, /* AF Nb */ 
{ PB_0 , (uint32_t) TIM1            , TIM1_CH2N               , 1    }, /* AF Nb */ 
{ PB_0 , (uint32_t) COMP1           , COMP1_INP2              , -1   }, /* AF Nb */ 
{ PB_0 , (uint32_t) ADC2            , ADC2_IN6                , 6   }, /* Analog Channel Nb */ 
{ PB_0 , (uint32_t) I2S3            , I2S3_SDI                , 5    }, /* AF Nb */ 
{ PB_0 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_0 , (uint32_t) TIM8            , TIM8_CH2N               , 3    }, /* AF Nb */ 
{ PB_0 , (uint32_t) TIM3            , TIM3_CH3                , 2    }, /* AF Nb */ 
{ PB_0 , (uint32_t) UART4           , UART4_CTS               , 8    }, /* AF Nb */ 
{ PB_0 , (uint32_t) USART2          , USART2_TX               , 7    }, /* AF Nb */ 
{ PB_0 , (uint32_t) XSPI1           , XSPI1_IO1               , 11   }, /* AF Nb */ 
{ PB_0 , (uint32_t) SPI3            , SPI3_MISO               , 5    }, /* AF Nb */ 
{ PB_1 , (uint32_t) ETH1            , ETH1_MII_RXD3           , 10   }, /* AF Nb */ 
{ PB_1 , (uint32_t) ADC2            , ADC2_IN7                , 7   }, /* Analog Channel Nb */ 
{ PB_1 , (uint32_t) SPI2            , SPI2_NSS                , 5    }, /* AF Nb */ 
{ PB_1 , (uint32_t) COMP1           , COMP1_OUT               , 14   }, /* AF Nb */ 
{ PB_1 , (uint32_t) COMP1           , COMP1_INM2              , -1   }, /* AF Nb */ 
{ PB_1 , (uint32_t) I2S2            , I2S2_WS                 , 5    }, /* AF Nb */ 
{ PB_1 , (uint32_t) TIM1            , TIM1_CH3N               , 1    }, /* AF Nb */ 
{ PB_1 , (uint32_t) I2S3            , I2S3_CK                 , 4    }, /* AF Nb */ 
{ PB_1 , (uint32_t) USART3          , USART3_RX               , 7    }, /* AF Nb */ 
{ PB_1 , (uint32_t) XSPI1           , XSPI1_IO0               , 11   }, /* AF Nb */ 
{ PB_1 , (uint32_t) TIM3            , TIM3_CH4                , 2    }, /* AF Nb */ 
{ PB_1 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_1 , (uint32_t) TIM8            , TIM8_CH3N               , 3    }, /* AF Nb */ 
{ PB_1 , (uint32_t) SPI3            , SPI3_SCK                , 4    }, /* AF Nb */ 
{ PB_1 , (uint32_t) ADC3            , ADC3_IN1                , 1   }, /* Analog Channel Nb */ 
{ PB_2 , (uint32_t) XSPI1           , XSPI1_CLK               , 9    }, /* AF Nb */ 
{ PB_2 , (uint32_t) SPI1            , SPI1_RDY                , 4    }, /* AF Nb */ 
{ PB_2 , (uint32_t) SPI2            , SPI2_SCK                , 6    }, /* AF Nb */ 
{ PB_2 , (uint32_t) ETH1            , ETH1_MII_RXD0           , 13   }, /* AF Nb */ 
{ PB_2 , (uint32_t) RTC             , RTC_OUT2                , 0    }, /* AF Nb */ 
{ PB_2 , (uint32_t) I2S2            , I2S2_CK                 , 6    }, /* AF Nb */ 
{ PB_2 , (uint32_t) TIM8            , TIM8_CH4N               , 3    }, /* AF Nb */ 
{ PB_2 , (uint32_t) ADC2            , ADC2_IN8                , 8   }, /* Analog Channel Nb */ 
{ PB_2 , (uint32_t) I2S3            , I2S3_SDO                , 7    }, /* AF Nb */ 
{ PB_2 , (uint32_t) LPTIM1          , LPTIM1_CH1              , 5    }, /* AF Nb */ 
{ PB_2 , (uint32_t) ETH1            , ETH1_RMII_RXD0          , 13   }, /* AF Nb */ 
{ PB_2 , (uint32_t) ADC3            , ADC3_IN2                , 2   }, /* Analog Channel Nb */ 
{ PB_2 , (uint32_t) COMP1           , COMP1_INP3              , -1   }, /* AF Nb */ 
{ PB_2 , (uint32_t) 0               , LSCO                    , -1   }, /* AF Nb */ 
{ PB_2 , (uint32_t) SPI3            , SPI3_MOSI               , 7    }, /* AF Nb */ 
{ PB_2 , (uint32_t) XSPI1           , XSPI1_DQS               , 11   }, /* AF Nb */ 
{ PB_2 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_11, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_11, (uint32_t) XSPI1           , XSPI1_NCLK              , 9    }, /* AF Nb */ 
{ PF_12, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_13, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_14, (uint32_t) TIM3            , TIM3_ETR                , 2    }, /* AF Nb */ 
{ PF_14, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PF_15, (uint32_t) I3C1            , I3C1_SDA                , 5    }, /* AF Nb */ 
{ PF_15, (uint32_t) TIM4            , TIM4_ETR                , 2    }, /* AF Nb */ 
{ PF_15, (uint32_t) ETH1            , ETH1_CLK                , 10   }, /* AF Nb */ 
{ PF_15, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_0 , (uint32_t) TIM4            , TIM4_CH1                , 2    }, /* AF Nb */ 
{ PG_0 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_1 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_1 , (uint32_t) SPI2            , SPI2_MOSI               , 7    }, /* AF Nb */ 
{ PG_1 , (uint32_t) I2S2            , I2S2_SDO                , 7    }, /* AF Nb */ 
{ PG_1 , (uint32_t) TIM4            , TIM4_CH2                , 2    }, /* AF Nb */ 
{ PE_7 , (uint32_t) ADC3            , ADC3_IN3                , 3   }, /* Analog Channel Nb */ 
{ PE_7 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_7 , (uint32_t) UART7           , UART7_RX                , 7    }, /* AF Nb */ 
{ PE_7 , (uint32_t) TIM1            , TIM1_ETR                , 1    }, /* AF Nb */ 
{ PE_7 , (uint32_t) XSPI1           , XSPI1_IO4               , 11   }, /* AF Nb */ 
{ PE_8 , (uint32_t) ADC3            , ADC3_IN4                , 4   }, /* Analog Channel Nb */ 
{ PE_8 , (uint32_t) TIM1            , TIM1_CH1N               , 1    }, /* AF Nb */ 
{ PE_8 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_8 , (uint32_t) XSPI1           , XSPI1_IO5               , 11   }, /* AF Nb */ 
{ PE_8 , (uint32_t) UART7           , UART7_TX                , 7    }, /* AF Nb */ 
{ PE_9 , (uint32_t) TIM1            , TIM1_CH1                , 1    }, /* AF Nb */ 
{ PE_9 , (uint32_t) UART7           , UART7_RTS               , 7    }, /* AF Nb */ 
{ PE_9 , (uint32_t) XSPI1           , XSPI1_IO6               , 11   }, /* AF Nb */ 
{ PE_9 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_9 , (uint32_t) ADC3            , ADC3_IN5                , 5   }, /* Analog Channel Nb */ 
{ PE_10, (uint32_t) XSPI1           , XSPI1_IO7               , 11   }, /* AF Nb */ 
{ PE_10, (uint32_t) ADC3            , ADC3_IN6                , 6   }, /* Analog Channel Nb */ 
{ PE_10, (uint32_t) TIM1            , TIM1_CH2N               , 1    }, /* AF Nb */ 
{ PE_10, (uint32_t) UART7           , UART7_CTS               , 7    }, /* AF Nb */ 
{ PE_10, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_11, (uint32_t) TIM1            , TIM1_CH2                , 1    }, /* AF Nb */ 
{ PE_11, (uint32_t) XSPI1           , XSPI1_NCS1              , 11   }, /* AF Nb */ 
{ PE_11, (uint32_t) SPI1            , SPI1_RDY                , 4    }, /* AF Nb */ 
{ PE_11, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_11, (uint32_t) ADC3            , ADC3_IN7                , 7   }, /* Analog Channel Nb */ 
{ PE_12, (uint32_t) ADC3            , ADC3_IN8                , 8   }, /* Analog Channel Nb */ 
{ PE_12, (uint32_t) COMP1           , COMP1_OUT               , 14   }, /* AF Nb */ 
{ PE_12, (uint32_t) TIM1            , TIM1_CH3N               , 1    }, /* AF Nb */ 
{ PE_12, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_12, (uint32_t) ETH1            , ETH1_MDIO               , 10   }, /* AF Nb */ 
{ PE_13, (uint32_t) ADC3            , ADC3_IN9                , 9   }, /* Analog Channel Nb */ 
{ PE_13, (uint32_t) TIM1            , TIM1_CH3                , 1    }, /* AF Nb */ 
{ PE_13, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_14, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_14, (uint32_t) TIM1            , TIM1_CH4                , 1    }, /* AF Nb */ 
{ PE_14, (uint32_t) ADC3            , ADC3_IN10               , 10  }, /* Analog Channel Nb */ 
{ PE_15, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_15, (uint32_t) ADC3            , ADC3_IN11               , 11  }, /* Analog Channel Nb */ 
{ PE_15, (uint32_t) TIM1            , TIM1_BKIN               , 1    }, /* AF Nb */ 
{ PE_15, (uint32_t) TIM1            , TIM1_CH4N               , 3    }, /* AF Nb */ 
{ PB_10, (uint32_t) SPI2            , SPI2_SCK                , 5    }, /* AF Nb */ 
{ PB_10, (uint32_t) XSPI1           , XSPI1_NCS1              , 9    }, /* AF Nb */ 
{ PB_10, (uint32_t) LPTIM1          , LPTIM1_IN1              , 3    }, /* AF Nb */ 
{ PB_10, (uint32_t) I2S2            , I2S2_CK                 , 5    }, /* AF Nb */ 
{ PB_10, (uint32_t) TIM8            , TIM8_CH1                , 2    }, /* AF Nb */ 
{ PB_10, (uint32_t) ETH1            , ETH1_MII_RX_ER          , 10   }, /* AF Nb */ 
{ PB_10, (uint32_t) USART3          , USART3_TX               , 7    }, /* AF Nb */ 
{ PB_10, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_10, (uint32_t) I2C2            , I2C2_SCL                , 4    }, /* AF Nb */ 
{ PB_10, (uint32_t) TIM2            , TIM2_CH3                , 1    }, /* AF Nb */ 
{ PB_12, (uint32_t) ETH1            , ETH1_RMII_TXD0          , 10   }, /* AF Nb */ 
{ PB_12, (uint32_t) SPI2            , SPI2_NSS                , 5    }, /* AF Nb */ 
{ PB_12, (uint32_t) TIM8            , TIM8_CH3                , 2    }, /* AF Nb */ 
{ PB_12, (uint32_t) FDCAN2          , FDCAN2_RX               , 9    }, /* AF Nb */ 
{ PB_12, (uint32_t) USART3          , USART3_CK               , 7    }, /* AF Nb */ 
{ PB_12, (uint32_t) I2S2            , I2S2_WS                 , 5    }, /* AF Nb */ 
{ PB_12, (uint32_t) TIM1            , TIM1_BKIN               , 1    }, /* AF Nb */ 
{ PB_12, (uint32_t) ETH1            , ETH1_MII_TXD0           , 10   }, /* AF Nb */ 
{ PB_12, (uint32_t) I2C2            , I2C2_SDA                , 4    }, /* AF Nb */ 
{ PB_12, (uint32_t) UART5           , UART5_RX                , 14   }, /* AF Nb */ 
{ PB_12, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_12, (uint32_t) XSPI1           , XSPI1_NCLK              , 11   }, /* AF Nb */ 
{ PB_13, (uint32_t) LPUART1         , LPUART1_RX              , 8    }, /* AF Nb */ 
{ PB_13, (uint32_t) SPI2            , SPI2_SCK                , 5    }, /* AF Nb */ 
{ PB_13, (uint32_t) USART3          , USART3_NSS              , 7    }, /* AF Nb */ 
{ PB_13, (uint32_t) UART5           , UART5_TX                , 14   }, /* AF Nb */ 
{ PB_13, (uint32_t) I2C2            , I2C2_SMBA               , 4    }, /* AF Nb */ 
{ PB_13, (uint32_t) ETH1            , ETH1_RMII_TX_EN         , 10   }, /* AF Nb */ 
{ PB_13, (uint32_t) ETH1            , ETH1_MII_TX_EN          , 10   }, /* AF Nb */ 
{ PB_13, (uint32_t) I2S2            , I2S2_CK                 , 5    }, /* AF Nb */ 
{ PB_13, (uint32_t) TIM8            , TIM8_CH2                , 2    }, /* AF Nb */ 
{ PB_13, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_13, (uint32_t) LPTIM1          , LPTIM1_CH1              , 3    }, /* AF Nb */ 
{ PB_13, (uint32_t) TIM1            , TIM1_CH1N               , 1    }, /* AF Nb */ 
{ PB_13, (uint32_t) FDCAN2          , FDCAN2_TX               , 9    }, /* AF Nb */ 
{ PB_13, (uint32_t) XSPI1           , XSPI1_DQS               , 11   }, /* AF Nb */ 
{ PB_13, (uint32_t) USART3          , USART3_CTS              , 7    }, /* AF Nb */ 
{ PB_14, (uint32_t) USART1          , USART1_TX               , 4    }, /* AF Nb */ 
{ PB_14, (uint32_t) TIM1            , TIM1_CH2N               , 1    }, /* AF Nb */ 
{ PB_14, (uint32_t) I2S2            , I2S2_SDI                , 5    }, /* AF Nb */ 
{ PB_14, (uint32_t) TIM8            , TIM8_CH2N               , 3    }, /* AF Nb */ 
{ PB_14, (uint32_t) UART4           , UART4_RTS               , 8    }, /* AF Nb */ 
{ PB_14, (uint32_t) SPI2            , SPI2_MISO               , 5    }, /* AF Nb */ 
{ PB_14, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_14, (uint32_t) USART3          , USART3_RTS              , 7    }, /* AF Nb */ 
{ PB_14, (uint32_t) TIM12           , TIM12_CH1               , 2    }, /* AF Nb */ 
{ PB_15, (uint32_t) ETH1            , ETH1_MII_TXD1           , 10   }, /* AF Nb */ 
{ PB_15, (uint32_t) SPI3            , SPI3_MOSI               , 7    }, /* AF Nb */ 
{ PB_15, (uint32_t) UART5           , UART5_RX                , 14   }, /* AF Nb */ 
{ PB_15, (uint32_t) USART1          , USART1_RX               , 4    }, /* AF Nb */ 
{ PB_15, (uint32_t) RTC             , RTC_REFIN               , 0    }, /* AF Nb */ 
{ PB_15, (uint32_t) I2S2            , I2S2_SDO                , 5    }, /* AF Nb */ 
{ PB_15, (uint32_t) TIM1            , TIM1_CH3N               , 1    }, /* AF Nb */ 
{ PB_15, (uint32_t) I2S3            , I2S3_SDO                , 7    }, /* AF Nb */ 
{ PB_15, (uint32_t) TIM12           , TIM12_CH2               , 2    }, /* AF Nb */ 
{ PB_15, (uint32_t) XSPI1           , XSPI1_IO0               , 9    }, /* AF Nb */ 
{ PB_15, (uint32_t) ETH1            , ETH1_RMII_TXD1          , 10   }, /* AF Nb */ 
{ PB_15, (uint32_t) SPI1            , SPI1_MOSI               , 6    }, /* AF Nb */ 
{ PB_15, (uint32_t) TIM8            , TIM8_CH3N               , 3    }, /* AF Nb */ 
{ PB_15, (uint32_t) SPI2            , SPI2_MOSI               , 5    }, /* AF Nb */ 
{ PB_15, (uint32_t) XSPI1           , XSPI1_CLK               , 11   }, /* AF Nb */ 
{ PB_15, (uint32_t) I2S1            , I2S1_SDO                , 6    }, /* AF Nb */ 
{ PB_15, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_15, (uint32_t) UART4           , UART4_CTS               , 8    }, /* AF Nb */ 
{ PB_15, (uint32_t) PVD             , PVD_IN                  , -1   }, /* AF Nb */ 
{ PD_8 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_8 , (uint32_t) ETH1            , ETH1_RMII_RXD0          , 10   }, /* AF Nb */ 
{ PD_8 , (uint32_t) USART3          , USART3_TX               , 7    }, /* AF Nb */ 
{ PD_8 , (uint32_t) ETH1            , ETH1_MII_RXD0           , 10   }, /* AF Nb */ 
{ PD_9 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_9 , (uint32_t) FDCAN2          , FDCAN2_RX               , 9    }, /* AF Nb */ 
{ PD_9 , (uint32_t) USART3          , USART3_RX               , 7    }, /* AF Nb */ 
{ PD_10, (uint32_t) ETH1            , ETH1_MII_CRS            , 10   }, /* AF Nb */ 
{ PD_10, (uint32_t) 0               , MCO2                    , 0    }, /* AF Nb */ 
{ PD_10, (uint32_t) USART3          , USART3_CK               , 7    }, /* AF Nb */ 
{ PD_10, (uint32_t) LPTIM1          , LPTIM1_CH2              , 1    }, /* AF Nb */ 
{ PD_10, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_11, (uint32_t) USART3          , USART3_NSS              , 7    }, /* AF Nb */ 
{ PD_11, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_11, (uint32_t) XSPI1           , XSPI1_IO0               , 9    }, /* AF Nb */ 
{ PD_11, (uint32_t) UART4           , UART4_RX                , 8    }, /* AF Nb */ 
{ PD_11, (uint32_t) LPTIM1          , LPTIM1_IN2              , 1    }, /* AF Nb */ 
{ PD_11, (uint32_t) USART3          , USART3_CTS              , 7    }, /* AF Nb */ 
{ PD_11, (uint32_t) ETH1            , ETH1_PTP_AUX_TS         , 10   }, /* AF Nb */ 
{ PD_12, (uint32_t) LPTIM1          , LPTIM1_IN1              , 1    }, /* AF Nb */ 
{ PD_12, (uint32_t) TIM4            , TIM4_CH1                , 2    }, /* AF Nb */ 
{ PD_12, (uint32_t) I3C1            , I3C1_SCL                , 5    }, /* AF Nb */ 
{ PD_12, (uint32_t) TIM8            , TIM8_CH1N               , 3    }, /* AF Nb */ 
{ PD_12, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_12, (uint32_t) XSPI1           , XSPI1_IO1               , 9    }, /* AF Nb */ 
{ PD_12, (uint32_t) USART3          , USART3_RTS              , 7    }, /* AF Nb */ 
{ PD_12, (uint32_t) UART4           , UART4_TX                , 8    }, /* AF Nb */ 
{ PD_13, (uint32_t) XSPI1           , XSPI1_IO2               , 11   }, /* AF Nb */ 
{ PD_13, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_13, (uint32_t) LPTIM1          , LPTIM1_CH1              , 1    }, /* AF Nb */ 
{ PD_13, (uint32_t) TIM8            , TIM8_CH2N               , 3    }, /* AF Nb */ 
{ PD_13, (uint32_t) XSPI1           , XSPI1_IO3               , 9    }, /* AF Nb */ 
{ PD_13, (uint32_t) I3C1            , I3C1_SDA                , 5    }, /* AF Nb */ 
{ PD_13, (uint32_t) TIM4            , TIM4_CH2                , 2    }, /* AF Nb */ 
{ PD_14, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_14, (uint32_t) TIM8            , TIM8_CH3N               , 3    }, /* AF Nb */ 
{ PD_14, (uint32_t) TIM4            , TIM4_CH3                , 2    }, /* AF Nb */ 
{ PD_15, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_15, (uint32_t) TIM8            , TIM8_CH4N               , 3    }, /* AF Nb */ 
{ PD_15, (uint32_t) TIM4            , TIM4_CH4                , 2    }, /* AF Nb */ 
{ PG_2 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_2 , (uint32_t) TIM4            , TIM4_CH3                , 2    }, /* AF Nb */ 
{ PG_2 , (uint32_t) TIM8            , TIM8_BKIN               , 3    }, /* AF Nb */ 
{ PG_3 , (uint32_t) TIM4            , TIM4_CH4                , 2    }, /* AF Nb */ 
{ PG_3 , (uint32_t) UART7           , UART7_RX                , 10   }, /* AF Nb */ 
{ PG_3 , (uint32_t) TIM8            , TIM8_BKIN2              , 3    }, /* AF Nb */ 
{ PG_3 , (uint32_t) ETH1            , ETH1_MII_RX_ER          , 13   }, /* AF Nb */ 
{ PG_3 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_4 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_4 , (uint32_t) TIM5            , TIM5_CH1                , 2    }, /* AF Nb */ 
{ PG_4 , (uint32_t) TIM1            , TIM1_BKIN2              , 1    }, /* AF Nb */ 
{ PG_5 , (uint32_t) TIM5            , TIM5_CH2                , 2    }, /* AF Nb */ 
{ PG_5 , (uint32_t) TIM1            , TIM1_ETR                , 1    }, /* AF Nb */ 
{ PG_5 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_6 , (uint32_t) XSPI1           , XSPI1_NCS1              , 11   }, /* AF Nb */ 
{ PG_6 , (uint32_t) SPI1            , SPI1_RDY                , 5    }, /* AF Nb */ 
{ PG_6 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_6 , (uint32_t) I3C1            , I3C1_SDA                , 3    }, /* AF Nb */ 
{ PG_6 , (uint32_t) TIM17           , TIM17_BKIN              , 1    }, /* AF Nb */ 
{ PG_6 , (uint32_t) TIM5            , TIM5_CH3                , 2    }, /* AF Nb */ 
{ PG_7 , (uint32_t) USART6          , USART6_CK               , 7    }, /* AF Nb */ 
{ PG_7 , (uint32_t) I3C1            , I3C1_SCL                , 3    }, /* AF Nb */ 
{ PG_7 , (uint32_t) TIM5            , TIM5_CH4                , 2    }, /* AF Nb */ 
{ PG_7 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_8 , (uint32_t) TIM5            , TIM5_ETR                , 2    }, /* AF Nb */ 
{ PG_8 , (uint32_t) ETH1            , ETH1_PPS_OUT            , 10   }, /* AF Nb */ 
{ PG_8 , (uint32_t) I2S3            , I2S3_SDO                , 5    }, /* AF Nb */ 
{ PG_8 , (uint32_t) USART6          , USART6_RTS              , 7    }, /* AF Nb */ 
{ PG_8 , (uint32_t) SPI3            , SPI3_MOSI               , 5    }, /* AF Nb */ 
{ PG_8 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_8 , (uint32_t) TIM8            , TIM8_ETR                , 3    }, /* AF Nb */ 
{ PC_6 , (uint32_t) I2S2            , I2S2_MCK                , 5    }, /* AF Nb */ 
{ PC_6 , (uint32_t) TIM8            , TIM8_CH1                , 3    }, /* AF Nb */ 
{ PC_6 , (uint32_t) USART6          , USART6_TX               , 7    }, /* AF Nb */ 
{ PC_6 , (uint32_t) TIM3            , TIM3_CH1                , 2    }, /* AF Nb */ 
{ PC_6 , (uint32_t) XSPI1           , XSPI1_IO3               , 11   }, /* AF Nb */ 
{ PC_6 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_6 , (uint32_t) XSPI1           , XSPI1_IO5               , 9    }, /* AF Nb */ 
{ PC_7 , (uint32_t) I2S3            , I2S3_MCK                , 6    }, /* AF Nb */ 
{ PC_7 , (uint32_t) TIM8            , TIM8_CH2                , 3    }, /* AF Nb */ 
{ PC_7 , (uint32_t) USART6          , USART6_RX               , 7    }, /* AF Nb */ 
{ PC_7 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_7 , (uint32_t) XSPI1           , XSPI1_IO6               , 9    }, /* AF Nb */ 
{ PC_7 , (uint32_t) TIM3            , TIM3_CH2                , 2    }, /* AF Nb */ 
{ PC_7 , (uint32_t) XSPI1           , XSPI1_IO4               , 11   }, /* AF Nb */ 
{ PC_8 , (uint32_t) 0               , TRACED1                 , 0    }, /* AF Nb */ 
{ PC_8 , (uint32_t) TIM8            , TIM8_CH3                , 3    }, /* AF Nb */ 
{ PC_8 , (uint32_t) USART6          , USART6_CK               , 7    }, /* AF Nb */ 
{ PC_8 , (uint32_t) UART5           , UART5_RTS               , 8    }, /* AF Nb */ 
{ PC_8 , (uint32_t) TIM3            , TIM3_CH3                , 2    }, /* AF Nb */ 
{ PC_8 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_9 , (uint32_t) 0               , MCO2                    , 0    }, /* AF Nb */ 
{ PC_9 , (uint32_t) UART5           , UART5_CTS               , 8    }, /* AF Nb */ 
{ PC_9 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_9 , (uint32_t) 0               , AUDIOCLK                , 5    }, /* AF Nb */ 
{ PC_9 , (uint32_t) TIM8            , TIM8_CH4                , 3    }, /* AF Nb */ 
{ PC_9 , (uint32_t) XSPI1           , XSPI1_IO0               , 7    }, /* AF Nb */ 
{ PC_9 , (uint32_t) TIM3            , TIM3_CH4                , 2    }, /* AF Nb */ 
{ PC_9 , (uint32_t) I2C1            , I2C1_SDA                , 9    }, /* AF Nb */ 
{ PC_9 , (uint32_t) XSPI1           , XSPI1_IO5               , 11   }, /* AF Nb */ 
{ PA_8 , (uint32_t) SPI2            , SPI2_MOSI               , 6    }, /* AF Nb */ 
{ PA_8 , (uint32_t) SPI1            , SPI1_RDY                , 5    }, /* AF Nb */ 
{ PA_8 , (uint32_t) TIM1            , TIM1_CH1                , 1    }, /* AF Nb */ 
{ PA_8 , (uint32_t) I2C1            , I2C1_SCL                , 9    }, /* AF Nb */ 
{ PA_8 , (uint32_t) I2S2            , I2S2_SDO                , 6    }, /* AF Nb */ 
{ PA_8 , (uint32_t) TIM15           , TIM15_CH2               , 4    }, /* AF Nb */ 
{ PA_8 , (uint32_t) USB             , USB_SOF                 , 13   }, /* AF Nb */ 
{ PA_8 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_8 , (uint32_t) 0               , MCO1                    , 0    }, /* AF Nb */ 
{ PA_8 , (uint32_t) TIM8            , TIM8_BKIN2              , 3    }, /* AF Nb */ 
{ PA_8 , (uint32_t) UART7           , UART7_RX                , 10   }, /* AF Nb */ 
{ PA_8 , (uint32_t) TIM5            , TIM5_CH4                , 8    }, /* AF Nb */ 
{ PA_8 , (uint32_t) TIM2            , TIM2_CH4                , 14   }, /* AF Nb */ 
{ PA_8 , (uint32_t) XSPI1           , XSPI1_IO6               , 11   }, /* AF Nb */ 
{ PA_8 , (uint32_t) I3C1            , I3C1_SDA                , 2    }, /* AF Nb */ 
{ PA_8 , (uint32_t) USART1          , USART1_CK               , 7    }, /* AF Nb */ 
{ PA_9 , (uint32_t) TIM1            , TIM1_CH2                , 1    }, /* AF Nb */ 
{ PA_9 , (uint32_t) SPI2            , SPI2_SCK                , 5    }, /* AF Nb */ 
{ PA_9 , (uint32_t) 0               , MCO2                    , 0    }, /* AF Nb */ 
{ PA_9 , (uint32_t) USART1          , USART1_TX               , 7    }, /* AF Nb */ 
{ PA_9 , (uint32_t) XSPI1           , XSPI1_IO7               , 11   }, /* AF Nb */ 
{ PA_9 , (uint32_t) I2C1            , I2C1_SMBA               , 9    }, /* AF Nb */ 
{ PA_9 , (uint32_t) I3C1            , I3C1_SCL                , 2    }, /* AF Nb */ 
{ PA_9 , (uint32_t) I2S2            , I2S2_CK                 , 5    }, /* AF Nb */ 
{ PA_9 , (uint32_t) TIM5            , TIM5_ETR                , 8    }, /* AF Nb */ 
{ PA_9 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_9 , (uint32_t) TIM8            , TIM8_CH2N               , 13   }, /* AF Nb */ 
{ PA_9 , (uint32_t) ETH1            , ETH1_MII_TX_ER          , 10   }, /* AF Nb */ 
{ PA_9 , (uint32_t) TIM15           , TIM15_CH1N              , 4    }, /* AF Nb */ 
{ PA_9 , (uint32_t) LPUART1         , LPUART1_TX              , 3    }, /* AF Nb */ 
{ PA_10, (uint32_t) LPUART1         , LPUART1_RX              , 3    }, /* AF Nb */ 
{ PA_10, (uint32_t) TIM1            , TIM1_CH3                , 1    }, /* AF Nb */ 
{ PA_10, (uint32_t) XSPI1           , XSPI1_CLK               , 11   }, /* AF Nb */ 
{ PA_10, (uint32_t) ETH1            , ETH1_CLK                , 13   }, /* AF Nb */ 
{ PA_10, (uint32_t) FDCAN2          , FDCAN2_TX               , 9    }, /* AF Nb */ 
{ PA_10, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_10, (uint32_t) USART1          , USART1_RX               , 7    }, /* AF Nb */ 
{ PA_10, (uint32_t) UART7           , UART7_TX                , 10   }, /* AF Nb */ 
{ PA_11, (uint32_t) TIM1            , TIM1_CH4                , 1    }, /* AF Nb */ 
{ PA_11, (uint32_t) USART1          , USART1_CTS              , 7    }, /* AF Nb */ 
{ PA_11, (uint32_t) USB             , USB_DM                  , -1   }, /* AF Nb */ 
{ PA_11, (uint32_t) SPI2            , SPI2_NSS                , 5    }, /* AF Nb */ 
{ PA_11, (uint32_t) I2S2            , I2S2_WS                 , 5    }, /* AF Nb */ 
{ PA_11, (uint32_t) FDCAN1          , FDCAN1_RX               , 9    }, /* AF Nb */ 
{ PA_11, (uint32_t) LPUART1         , LPUART1_CTS             , 3    }, /* AF Nb */ 
{ PA_11, (uint32_t) XSPI1           , XSPI1_NCS2              , 11   }, /* AF Nb */ 
{ PA_11, (uint32_t) UART4           , UART4_RX                , 6    }, /* AF Nb */ 
{ PA_11, (uint32_t) USART2          , USART2_TX               , 4    }, /* AF Nb */ 
{ PA_11, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_11, (uint32_t) I2C2            , I2C2_SCL                , 8    }, /* AF Nb */ 
{ PA_11, (uint32_t) USART1          , USART1_NSS              , 7    }, /* AF Nb */ 
{ PA_12, (uint32_t) I2C2            , I2C2_SDA                , 8    }, /* AF Nb */ 
{ PA_12, (uint32_t) SPI2            , SPI2_SCK                , 5    }, /* AF Nb */ 
{ PA_12, (uint32_t) FDCAN1          , FDCAN1_TX               , 9    }, /* AF Nb */ 
{ PA_12, (uint32_t) USART2          , USART2_RX               , 4    }, /* AF Nb */ 
{ PA_12, (uint32_t) I2S2            , I2S2_CK                 , 5    }, /* AF Nb */ 
{ PA_12, (uint32_t) USART1          , USART1_RTS              , 7    }, /* AF Nb */ 
{ PA_12, (uint32_t) TIM1            , TIM1_ETR                , 1    }, /* AF Nb */ 
{ PA_12, (uint32_t) LPUART1         , LPUART1_RTS             , 3    }, /* AF Nb */ 
{ PA_12, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_12, (uint32_t) USB             , USB_DP                  , -1   }, /* AF Nb */ 
{ PA_12, (uint32_t) UART4           , UART4_TX                , 6    }, /* AF Nb */ 
{ PA_13, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_13, (uint32_t) 0               , SWDIO                   , 0    }, /* AF Nb */ 
{ PA_13, (uint32_t) 0               , JTMS                    , 0    }, /* AF Nb */ 
{ PA_13, (uint32_t) COMP1           , COMP1_OUT               , 14   }, /* AF Nb */ 
{ PH_3 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_14, (uint32_t) 0               , JTCK                    , 0    }, /* AF Nb */ 
{ PA_14, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_14, (uint32_t) 0               , SWCLK                   , 0    }, /* AF Nb */ 
{ PA_15, (uint32_t) SPI3            , SPI3_NSS                , 6    }, /* AF Nb */ 
{ PA_15, (uint32_t) TIM1            , TIM1_CH2N               , 2    }, /* AF Nb */ 
{ PA_15, (uint32_t) USART1          , USART1_TX               , 11   }, /* AF Nb */ 
{ PA_15, (uint32_t) I2C2            , I2C2_SMBA               , 4    }, /* AF Nb */ 
{ PA_15, (uint32_t) LPTIM1          , LPTIM1_ETR              , 3    }, /* AF Nb */ 
{ PA_15, (uint32_t) I2S3            , I2S3_WS                 , 6    }, /* AF Nb */ 
{ PA_15, (uint32_t) TIM2            , TIM2_CH1                , 1    }, /* AF Nb */ 
{ PA_15, (uint32_t) TIM2            , TIM2_ETR                , 14   }, /* AF Nb */ 
{ PA_15, (uint32_t) TIM8            , TIM8_CH4N               , 13   }, /* AF Nb */ 
{ PA_15, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PA_15, (uint32_t) 0               , JTDI                    , 0    }, /* AF Nb */ 
{ PA_15, (uint32_t) I2S1            , I2S1_WS                 , 5    }, /* AF Nb */ 
{ PA_15, (uint32_t) UART4           , UART4_RTS               , 8    }, /* AF Nb */ 
{ PA_15, (uint32_t) SPI1            , SPI1_NSS                , 5    }, /* AF Nb */ 
{ PA_15, (uint32_t) USART2          , USART2_CK               , 7    }, /* AF Nb */ 
{ PA_15, (uint32_t) ETH1            , ETH1_PHY_INTN           , 10   }, /* AF Nb */ 
{ PC_10, (uint32_t) ETH1            , ETH1_RMII_TXD0          , 10   }, /* AF Nb */ 
{ PC_10, (uint32_t) I3C1            , I3C1_SCL                , 4    }, /* AF Nb */ 
{ PC_10, (uint32_t) TIM8            , TIM8_CH1N               , 3    }, /* AF Nb */ 
{ PC_10, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_10, (uint32_t) UART4           , UART4_TX                , 8    }, /* AF Nb */ 
{ PC_10, (uint32_t) ETH1            , ETH1_MII_TXD0           , 10   }, /* AF Nb */ 
{ PC_10, (uint32_t) I2S3            , I2S3_CK                 , 6    }, /* AF Nb */ 
{ PC_10, (uint32_t) USART3          , USART3_TX               , 7    }, /* AF Nb */ 
{ PC_10, (uint32_t) XSPI1           , XSPI1_IO1               , 9    }, /* AF Nb */ 
{ PC_10, (uint32_t) SPI3            , SPI3_SCK                , 6    }, /* AF Nb */ 
{ PC_11, (uint32_t) XSPI1           , XSPI1_NCS1              , 9    }, /* AF Nb */ 
{ PC_11, (uint32_t) I2S3            , I2S3_SDI                , 6    }, /* AF Nb */ 
{ PC_11, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_11, (uint32_t) TIM8            , TIM8_CH2N               , 3    }, /* AF Nb */ 
{ PC_11, (uint32_t) USART3          , USART3_RX               , 7    }, /* AF Nb */ 
{ PC_11, (uint32_t) UART4           , UART4_RX                , 8    }, /* AF Nb */ 
{ PC_11, (uint32_t) I3C1            , I3C1_SDA                , 4    }, /* AF Nb */ 
{ PC_11, (uint32_t) SPI3            , SPI3_MISO               , 6    }, /* AF Nb */ 
{ PC_12, (uint32_t) 0               , TRACED3                 , 0    }, /* AF Nb */ 
{ PC_12, (uint32_t) UART5           , UART5_TX                , 8    }, /* AF Nb */ 
{ PC_12, (uint32_t) TIM15           , TIM15_CH1               , 2    }, /* AF Nb */ 
{ PC_12, (uint32_t) ETH1            , ETH1_PPS_OUT            , 10   }, /* AF Nb */ 
{ PC_12, (uint32_t) USART3          , USART3_CK               , 7    }, /* AF Nb */ 
{ PC_12, (uint32_t) I2S3            , I2S3_SDO                , 6    }, /* AF Nb */ 
{ PC_12, (uint32_t) SPI3            , SPI3_MOSI               , 6    }, /* AF Nb */ 
{ PC_12, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PC_12, (uint32_t) TIM8            , TIM8_CH3N               , 3    }, /* AF Nb */ 
{ PD_0 , (uint32_t) TIM8            , TIM8_CH4N               , 3    }, /* AF Nb */ 
{ PD_0 , (uint32_t) FDCAN1          , FDCAN1_RX               , 9    }, /* AF Nb */ 
{ PD_0 , (uint32_t) XSPI1           , XSPI1_NCS2              , 11   }, /* AF Nb */ 
{ PD_0 , (uint32_t) UART4           , UART4_RX                , 8    }, /* AF Nb */ 
{ PD_0 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_1 , (uint32_t) FDCAN1          , FDCAN1_TX               , 9    }, /* AF Nb */ 
{ PD_1 , (uint32_t) ETH1            , ETH1_RMII_CRS_DV        , 10   }, /* AF Nb */ 
{ PD_1 , (uint32_t) ETH1            , ETH1_MII_RX_DV          , 10   }, /* AF Nb */ 
{ PD_1 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_1 , (uint32_t) UART4           , UART4_TX                , 8    }, /* AF Nb */ 
{ PD_2 , (uint32_t) TIM15           , TIM15_BKIN              , 4    }, /* AF Nb */ 
{ PD_2 , (uint32_t) 0               , TRACED2                 , 0    }, /* AF Nb */ 
{ PD_2 , (uint32_t) TIM3            , TIM3_ETR                , 2    }, /* AF Nb */ 
{ PD_2 , (uint32_t) 0               , WKUP7                   , -1   }, /* AF Nb */ 
{ PD_2 , (uint32_t) XSPI1           , XSPI1_NCS2              , 9    }, /* AF Nb */ 
{ PD_2 , (uint32_t) UART5           , UART5_RX                , 8    }, /* AF Nb */ 
{ PD_2 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_3 , (uint32_t) USART2          , USART2_CTS              , 7    }, /* AF Nb */ 
{ PD_3 , (uint32_t) SPI2            , SPI2_SCK                , 5    }, /* AF Nb */ 
{ PD_3 , (uint32_t) USART2          , USART2_NSS              , 7    }, /* AF Nb */ 
{ PD_3 , (uint32_t) I2S2            , I2S2_CK                 , 5    }, /* AF Nb */ 
{ PD_3 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_4 , (uint32_t) USART2          , USART2_RTS              , 7    }, /* AF Nb */ 
{ PD_4 , (uint32_t) XSPI1           , XSPI1_IO4               , 11   }, /* AF Nb */ 
{ PD_4 , (uint32_t) ETH1            , ETH1_CLK                , 10   }, /* AF Nb */ 
{ PD_4 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_5 , (uint32_t) FDCAN1          , FDCAN1_TX               , 9    }, /* AF Nb */ 
{ PD_5 , (uint32_t) ETH1            , ETH1_MII_CRS            , 10   }, /* AF Nb */ 
{ PD_5 , (uint32_t) TIM1            , TIM1_CH4N               , 1    }, /* AF Nb */ 
{ PD_5 , (uint32_t) USART2          , USART2_TX               , 7    }, /* AF Nb */ 
{ PD_5 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_5 , (uint32_t) SPI2            , SPI2_RDY                , 5    }, /* AF Nb */ 
{ PD_5 , (uint32_t) XSPI1           , XSPI1_IO5               , 11   }, /* AF Nb */ 
{ PD_6 , (uint32_t) USART2          , USART2_RX               , 7    }, /* AF Nb */ 
{ PD_6 , (uint32_t) XSPI1           , XSPI1_IO6               , 11   }, /* AF Nb */ 
{ PD_6 , (uint32_t) I2S3            , I2S3_SDO                , 5    }, /* AF Nb */ 
{ PD_6 , (uint32_t) SPI3            , SPI3_MOSI               , 5    }, /* AF Nb */ 
{ PD_6 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_7 , (uint32_t) XSPI1           , XSPI1_IO7               , 11   }, /* AF Nb */ 
{ PD_7 , (uint32_t) I2S1            , I2S1_SDO                , 5    }, /* AF Nb */ 
{ PD_7 , (uint32_t) I2S3            , I2S3_SDI                , 6    }, /* AF Nb */ 
{ PD_7 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PD_7 , (uint32_t) SPI1            , SPI1_MOSI               , 5    }, /* AF Nb */ 
{ PD_7 , (uint32_t) USART2          , USART2_CK               , 7    }, /* AF Nb */ 
{ PD_7 , (uint32_t) SPI3            , SPI3_MISO               , 6    }, /* AF Nb */ 
{ PG_9 , (uint32_t) SPI1            , SPI1_MISO               , 5    }, /* AF Nb */ 
{ PG_9 , (uint32_t) USART6          , USART6_RX               , 7    }, /* AF Nb */ 
{ PG_9 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_9 , (uint32_t) XSPI1           , XSPI1_IO6               , 9    }, /* AF Nb */ 
{ PG_9 , (uint32_t) I2S1            , I2S1_SDI                , 5    }, /* AF Nb */ 
{ PG_10, (uint32_t) I2S1            , I2S1_WS                 , 5    }, /* AF Nb */ 
{ PG_10, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_10, (uint32_t) SPI1            , SPI1_NSS                , 5    }, /* AF Nb */ 
{ PG_10, (uint32_t) USART6          , USART6_CK               , 7    }, /* AF Nb */ 
{ PG_11, (uint32_t) SPI1            , SPI1_SCK                , 5    }, /* AF Nb */ 
{ PG_11, (uint32_t) ETH1            , ETH1_RMII_TX_EN         , 10   }, /* AF Nb */ 
{ PG_11, (uint32_t) ETH1            , ETH1_MII_TX_EN          , 10   }, /* AF Nb */ 
{ PG_11, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_11, (uint32_t) LPTIM1          , LPTIM1_IN2              , 1    }, /* AF Nb */ 
{ PG_11, (uint32_t) I2S1            , I2S1_CK                 , 5    }, /* AF Nb */ 
{ PG_12, (uint32_t) LPTIM1          , LPTIM1_IN1              , 1    }, /* AF Nb */ 
{ PG_12, (uint32_t) ETH1            , ETH1_MII_TXD1           , 10   }, /* AF Nb */ 
{ PG_12, (uint32_t) USART6          , USART6_RTS              , 7    }, /* AF Nb */ 
{ PG_12, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_12, (uint32_t) ETH1            , ETH1_RMII_TXD1          , 10   }, /* AF Nb */ 
{ PG_13, (uint32_t) USART6          , USART6_NSS              , 7    }, /* AF Nb */ 
{ PG_13, (uint32_t) 0               , TRACED0                 , 0    }, /* AF Nb */ 
{ PG_13, (uint32_t) ETH1            , ETH1_RMII_TXD0          , 10   }, /* AF Nb */ 
{ PG_13, (uint32_t) ETH1            , ETH1_MII_TXD0           , 10   }, /* AF Nb */ 
{ PG_13, (uint32_t) LPTIM1          , LPTIM1_CH1              , 1    }, /* AF Nb */ 
{ PG_13, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_13, (uint32_t) USART6          , USART6_CTS              , 7    }, /* AF Nb */ 
{ PG_14, (uint32_t) XSPI1           , XSPI1_IO7               , 9    }, /* AF Nb */ 
{ PG_14, (uint32_t) 0               , TRACED1                 , 0    }, /* AF Nb */ 
{ PG_14, (uint32_t) LPTIM1          , LPTIM1_ETR              , 1    }, /* AF Nb */ 
{ PG_14, (uint32_t) ETH1            , ETH1_MII_TXD1           , 10   }, /* AF Nb */ 
{ PG_14, (uint32_t) USART6          , USART6_TX               , 7    }, /* AF Nb */ 
{ PG_14, (uint32_t) LPTIM1          , LPTIM1_CH2              , 4    }, /* AF Nb */ 
{ PG_14, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_14, (uint32_t) ETH1            , ETH1_RMII_TXD1          , 10   }, /* AF Nb */ 
{ PG_15, (uint32_t) USART6          , USART6_NSS              , 7    }, /* AF Nb */ 
{ PG_15, (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PG_15, (uint32_t) USART6          , USART6_CTS              , 7    }, /* AF Nb */ 
{ PB_3 , (uint32_t) SPI1            , SPI1_SCK                , 5    }, /* AF Nb */ 
{ PB_3 , (uint32_t) 0               , JTDO                    , 0    }, /* AF Nb */ 
{ PB_3 , (uint32_t) ETH1            , ETH1_MDC                , 12   }, /* AF Nb */ 
{ PB_3 , (uint32_t) TIM8            , TIM8_CH1                , 13   }, /* AF Nb */ 
{ PB_3 , (uint32_t) LPUART1         , LPUART1_TX              , 8    }, /* AF Nb */ 
{ PB_3 , (uint32_t) TIM2            , TIM2_CH2                , 1    }, /* AF Nb */ 
{ PB_3 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_3 , (uint32_t) UART5           , UART5_RTS               , 14   }, /* AF Nb */ 
{ PB_3 , (uint32_t) I2C2            , I2C2_SCL                , 9    }, /* AF Nb */ 
{ PB_3 , (uint32_t) I2S3            , I2S3_CK                 , 6    }, /* AF Nb */ 
{ PB_3 , (uint32_t) USART3          , USART3_TX               , 11   }, /* AF Nb */ 
{ PB_3 , (uint32_t) I2C2            , I2C2_SDA                , 4    }, /* AF Nb */ 
{ PB_3 , (uint32_t) CRS             , CRS_SYNC                , 10   }, /* AF Nb */ 
{ PB_3 , (uint32_t) TIM5            , TIM5_CH3                , 3    }, /* AF Nb */ 
{ PB_3 , (uint32_t) 0               , TRACESWO                , 0    }, /* AF Nb */ 
{ PB_3 , (uint32_t) SPI3            , SPI3_SCK                , 6    }, /* AF Nb */ 
{ PB_3 , (uint32_t) I2S1            , I2S1_CK                 , 5    }, /* AF Nb */ 
{ PB_4 , (uint32_t) I2C2            , I2C2_SDA                , 9    }, /* AF Nb */ 
{ PB_4 , (uint32_t) I3C1            , I3C1_SCL                , 3    }, /* AF Nb */ 
{ PB_4 , (uint32_t) SPI2            , SPI2_NSS                , 7    }, /* AF Nb */ 
{ PB_4 , (uint32_t) SPI1            , SPI1_MISO               , 5    }, /* AF Nb */ 
{ PB_4 , (uint32_t) TIM16           , TIM16_BKIN              , 10   }, /* AF Nb */ 
{ PB_4 , (uint32_t) I2S3            , I2S3_SDI                , 6    }, /* AF Nb */ 
{ PB_4 , (uint32_t) TIM8            , TIM8_CH2                , 13   }, /* AF Nb */ 
{ PB_4 , (uint32_t) UART5           , UART5_CTS               , 14   }, /* AF Nb */ 
{ PB_4 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_4 , (uint32_t) LPTIM1          , LPTIM1_CH2              , 4    }, /* AF Nb */ 
{ PB_4 , (uint32_t) I2S2            , I2S2_WS                 , 7    }, /* AF Nb */ 
{ PB_4 , (uint32_t) USART3          , USART3_RX               , 11   }, /* AF Nb */ 
{ PB_4 , (uint32_t) LPUART1         , LPUART1_CTS             , 8    }, /* AF Nb */ 
{ PB_4 , (uint32_t) TIM3            , TIM3_CH1                , 2    }, /* AF Nb */ 
{ PB_4 , (uint32_t) 0               , NJTRST                  , 0    }, /* AF Nb */ 
{ PB_4 , (uint32_t) I2S1            , I2S1_SDI                , 5    }, /* AF Nb */ 
{ PB_4 , (uint32_t) SPI3            , SPI3_MISO               , 6    }, /* AF Nb */ 
{ PB_4 , (uint32_t) ETH1            , ETH1_MDIO               , 12   }, /* AF Nb */ 
{ PB_5 , (uint32_t) I2S1            , I2S1_SDO                , 5    }, /* AF Nb */ 
{ PB_5 , (uint32_t) TIM3            , TIM3_CH2                , 2    }, /* AF Nb */ 
{ PB_5 , (uint32_t) I2C1            , I2C1_SMBA               , 4    }, /* AF Nb */ 
{ PB_5 , (uint32_t) FDCAN2          , FDCAN2_RX               , 9    }, /* AF Nb */ 
{ PB_5 , (uint32_t) TIM8            , TIM8_CH3                , 13   }, /* AF Nb */ 
{ PB_5 , (uint32_t) ETH1            , ETH1_PPS_OUT            , 10   }, /* AF Nb */ 
{ PB_5 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_5 , (uint32_t) USART3          , USART3_CK               , 11   }, /* AF Nb */ 
{ PB_5 , (uint32_t) I2S3            , I2S3_SDO                , 7    }, /* AF Nb */ 
{ PB_5 , (uint32_t) UART5           , UART5_RX                , 14   }, /* AF Nb */ 
{ PB_5 , (uint32_t) SPI1            , SPI1_MOSI               , 5    }, /* AF Nb */ 
{ PB_5 , (uint32_t) LPUART1         , LPUART1_RTS             , 8    }, /* AF Nb */ 
{ PB_5 , (uint32_t) SPI3            , SPI3_MOSI               , 7    }, /* AF Nb */ 
{ PB_5 , (uint32_t) TIM17           , TIM17_BKIN              , 1    }, /* AF Nb */ 
{ PB_5 , (uint32_t) I3C1            , I3C1_SDA                , 3    }, /* AF Nb */ 
{ PB_6 , (uint32_t) I2C1            , I2C1_SCL                , 4    }, /* AF Nb */ 
{ PB_6 , (uint32_t) USART1          , USART1_TX               , 7    }, /* AF Nb */ 
{ PB_6 , (uint32_t) USART3          , USART3_NSS              , 11   }, /* AF Nb */ 
{ PB_6 , (uint32_t) UART5           , UART5_TX                , 14   }, /* AF Nb */ 
{ PB_6 , (uint32_t) TIM4            , TIM4_CH1                , 2    }, /* AF Nb */ 
{ PB_6 , (uint32_t) I3C1            , I3C1_SCL                , 3    }, /* AF Nb */ 
{ PB_6 , (uint32_t) TIM16           , TIM16_CH1N              , 10   }, /* AF Nb */ 
{ PB_6 , (uint32_t) I2S3            , I2S3_SDI                , 6    }, /* AF Nb */ 
{ PB_6 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_6 , (uint32_t) ETH1            , ETH1_MII_TX_ER          , 12   }, /* AF Nb */ 
{ PB_6 , (uint32_t) TIM8            , TIM8_CH4                , 13   }, /* AF Nb */ 
{ PB_6 , (uint32_t) FDCAN2          , FDCAN2_TX               , 9    }, /* AF Nb */ 
{ PB_6 , (uint32_t) LPUART1         , LPUART1_TX              , 8    }, /* AF Nb */ 
{ PB_6 , (uint32_t) SPI3            , SPI3_MISO               , 6    }, /* AF Nb */ 
{ PB_6 , (uint32_t) USART3          , USART3_CTS              , 11   }, /* AF Nb */ 
{ PB_7 , (uint32_t) LPUART1         , LPUART1_RX              , 8    }, /* AF Nb */ 
{ PB_7 , (uint32_t) FDCAN1          , FDCAN1_TX               , 9    }, /* AF Nb */ 
{ PB_7 , (uint32_t) TIM16           , TIM16_CH1               , 10   }, /* AF Nb */ 
{ PB_7 , (uint32_t) TIM17           , TIM17_CH1N              , 1    }, /* AF Nb */ 
{ PB_7 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_7 , (uint32_t) 0               , WKUP5                   , -1   }, /* AF Nb */ 
{ PB_7 , (uint32_t) I3C1            , I3C1_SDA                , 3    }, /* AF Nb */ 
{ PB_7 , (uint32_t) TIM4            , TIM4_CH2                , 2    }, /* AF Nb */ 
{ PB_7 , (uint32_t) I2S3            , I2S3_CK                 , 6    }, /* AF Nb */ 
{ PB_7 , (uint32_t) I2C1            , I2C1_SDA                , 4    }, /* AF Nb */ 
{ PB_7 , (uint32_t) USART1          , USART1_RX               , 7    }, /* AF Nb */ 
{ PB_7 , (uint32_t) USART3          , USART3_RTS              , 11   }, /* AF Nb */ 
{ PB_7 , (uint32_t) SPI3            , SPI3_SCK                , 6    }, /* AF Nb */ 
{ PH_2 , (uint32_t) TIM17           , TIM17_CH1N              , 1    }, /* AF Nb */ 
{ PH_2 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PH_2 , (uint32_t) 0               , MCO1                    , 0    }, /* AF Nb */ 
{ PH_2 , (uint32_t) FDCAN1          , FDCAN1_RX               , 9    }, /* AF Nb */ 
{ PH_2 , (uint32_t) LPTIM1          , LPTIM1_IN2              , 3    }, /* AF Nb */ 
{ PB_8 , (uint32_t) I2C1            , I2C1_SCL                , 4    }, /* AF Nb */ 
{ PB_8 , (uint32_t) XSPI1           , XSPI1_NCS1              , 11   }, /* AF Nb */ 
{ PB_8 , (uint32_t) TIM4            , TIM4_CH3                , 2    }, /* AF Nb */ 
{ PB_8 , (uint32_t) SPI3            , SPI3_NSS                , 6    }, /* AF Nb */ 
{ PB_8 , (uint32_t) I2S3            , I2S3_WS                 , 6    }, /* AF Nb */ 
{ PB_8 , (uint32_t) I3C1            , I3C1_SCL                , 3    }, /* AF Nb */ 
{ PB_8 , (uint32_t) ETH1            , ETH1_MII_TXD3           , 10   }, /* AF Nb */ 
{ PB_8 , (uint32_t) FDCAN1          , FDCAN1_RX               , 9    }, /* AF Nb */ 
{ PB_8 , (uint32_t) TIM17           , TIM17_CH1               , 1    }, /* AF Nb */ 
{ PB_8 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_8 , (uint32_t) UART4           , UART4_RX                , 8    }, /* AF Nb */ 
{ PB_9 , (uint32_t) FDCAN1          , FDCAN1_TX               , 9    }, /* AF Nb */ 
{ PB_9 , (uint32_t) I2C1            , I2C1_SDA                , 4    }, /* AF Nb */ 
{ PB_9 , (uint32_t) SPI2            , SPI2_NSS                , 5    }, /* AF Nb */ 
{ PB_9 , (uint32_t) TIM4            , TIM4_CH4                , 2    }, /* AF Nb */ 
{ PB_9 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PB_9 , (uint32_t) UART4           , UART4_TX                , 8    }, /* AF Nb */ 
{ PB_9 , (uint32_t) I2S2            , I2S2_WS                 , 5    }, /* AF Nb */ 
{ PB_9 , (uint32_t) I2S3            , I2S3_CK                 , 6    }, /* AF Nb */ 
{ PB_9 , (uint32_t) I3C1            , I3C1_SDA                , 3    }, /* AF Nb */ 
{ PB_9 , (uint32_t) SPI3            , SPI3_SCK                , 6    }, /* AF Nb */ 
{ PE_0 , (uint32_t) TIM4            , TIM4_ETR                , 2    }, /* AF Nb */ 
{ PE_0 , (uint32_t) SPI3            , SPI3_RDY                , 6    }, /* AF Nb */ 
{ PE_0 , (uint32_t) LPTIM1          , LPTIM1_ETR              , 1    }, /* AF Nb */ 
{ PE_0 , (uint32_t) FDCAN1          , FDCAN1_RX               , 9    }, /* AF Nb */ 
{ PE_0 , (uint32_t) XSPI1           , XSPI1_NCS2              , 11   }, /* AF Nb */ 
{ PE_0 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
{ PE_1 , (uint32_t) LPTIM1          , LPTIM1_IN2              , 1    }, /* AF Nb */ 
{ PE_1 , (uint32_t) FDCAN1          , FDCAN1_TX               , 9    }, /* AF Nb */ 
{ PE_1 , (uint32_t) 0               , EVENTOUT                , 15   }, /* AF Nb */ 
};
const uint32_t DS_PinsCount = sizeof(DS_Pins)/sizeof(DS_Pins[0]);
const GPIO_TypeDef* IO_GPIOx[8] = {
GPIOA,
GPIOB,
GPIOC,
GPIOD,
GPIOE,
GPIOF,
GPIOG,
GPIOH,
};
const uint16_t pGPIO_PinValidMask[8] = {
0xffff,
0xf7ff,
0xffff,
0xffff,
0xffff,
0xffff,
0xffff,
0x803f,
};

