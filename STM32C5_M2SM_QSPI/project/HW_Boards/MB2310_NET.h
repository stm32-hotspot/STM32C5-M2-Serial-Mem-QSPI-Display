/**
  ******************************************************************************
  * @file           : MB2210_NET.h
  * @brief          : Python script generated from board Altium's NETLIST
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

#ifndef MB2310_NET_h
#define MB2310_NET_h

typedef enum { // The component names 
NoNetComponent = 0, // no compoent, end of component cluster
B1, // SW_BLUE_KSC721JLFS, Switch tactile, SPST-NO, 32V, 50mA, 6.2x6.2mm in 6.2x6.2mm from C&K 
B2, // SW_BLACK_KSC321JLFS, Switch tactile, SPST-NO, 32V, 50mA, 6.2x6.2mm in 6.2x6.2mm from C&K 
B3, // SW-PUSH-CMS_KMR2_BLACK, Switch tactile, SPST-NO, 32V, 50mA, 2.8x4.6mm in 2.8x4.6mm from C&K 
CN1, // USB_TYPE_C_Receptacle, USB_TypeC, 24 pins, RA, SMD, T=2.96mm in package unknown from AMPHENOL CS 
CN2, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
CN3, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
CN4, // Header 10x2, Header, 10x2, 1.27mm, VR, SMT, T=3.05 mm in package unknown from SAMTEC 
CN5, // Socket 10x1, Socket, 10x1, 2.54mm, VR, TH, T=8.51mm/10mm in package unknown from SAMTEC 
CN6, // Socket 8x1, Socket, 8x1, 2.54mm, VR, TH, T=8.51mm/10mm in package unknown from SAMTEC 
CN7, // Header 19x2, Header, 19x2, 1.27mm, VR, SMD, T=7.24mm in package unknown from SAMTEC 
CN8, // Socket 6x1, Socket, 6x1, 2.54mm, VR, TH, T=8.51mm/10mm in package unknown from SAMTEC 
CN9, // Socket 8x1, Socket, 8x1, 2.54mm, VR, TH, T=8.51mm/10mm in package unknown from SAMTEC 
CN10, // Header 19x2, Header, 19x2, 1.27mm, VR, SMD, T=7.24mm in package unknown from SAMTEC 
CN11, // Header 16x2, Header, 16x2, 2.54mm, VR, TH, T=5.84mm/8.38mm in TSW from SAMTEC 
CN12, // Header 16x2, Header, 16x2, 2.54mm, VR, TH, T=5.84mm/8.38mm in TSW from SAMTEC 
CN13, // USB_TYPE_C_Receptacle, USB_TypeC, 24 pins, RA, SMD, T=2.96mm in package unknown from AMPHENOL CS 
CN14, // CON_RJ45_KRJ-CB4.2GYZNL, No Description in package unknown from Manufacturer unknown 
CN15, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
CN16, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
CN17, // Header 4x1, Low profile disconnectable style connector in package unknown from JST 
CN18, // Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=5.84mm/10.16mm in package unknown from SAMTEC 
CN19, // M2-Generic_Socket-KeyA, No Description in package unknown from Manufacturer unknown 
CN20, // Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=5.84mm/10.16mm in package unknown from SAMTEC 
CN21, // Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=5.84mm/10.16mm in package unknown from SAMTEC 
JP1, // Jumper_Header 4x2 Fitted 1-2, Header, 4x2, 2.54mm, VR, TH, T=5.84mm/2.54mm in package unknown from SAMTEC 
JP2, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
JP3, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
JP4, // Jumper_Header 3x1, Header, 3x1, 1.27mm, RA, SMD, T=3.18mm in package unknown from SAMTEC 
JP5, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
JP6, // Jumper_Header 3x1, Header, 3x1, 1.27mm, RA, SMD, T=3.18mm in package unknown from SAMTEC 
JP7, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
JP8, // Jumper_Header 2x1, Header, 2x1, 2.54mm, VR, TH, T=8.54mm in package unknown from WURTH ELEKTRONIK 
LD1, // LED_green, LED, Green, 2V, 20mA, 0603 in 0603 from EVERLIGHT 
LD2, // LED_red, LED, Red, 2V35, 20mA, 0603 in 0603 from EVERLIGHT 
LD3, // LED_blue, LED, Blue, VF: Min=2.5V, Max=3.1V, 10mA, 0603 in 0603  from EVERLIGHT 
LD4, // LED_BICOLOR, LED Bicolor, Red/Green, 2V, 20mA, 4-PLCC in 4-PLCC from WURTH ELEKTRONIK 
LD5, // LED_green, LED, Green, 2V, 20mA, 0603 in 0603 from EVERLIGHT 
LD6, // LED_BICOLOR, LED Bicolor, Red/Green, 2V, 20mA, 4-PLCC in 4-PLCC from WURTH ELEKTRONIK 
LD7, // LED_green, LED, Green, 2V, 20mA, 0603 in 0603 from EVERLIGHT 
TP1, // Test Point, Test Point, SMD, 2mm square in package unknown from Manufacturer unknown 
TP2, // Test Point, Test Point, SMD, 2mm square in package unknown from Manufacturer unknown 
TP3, // Test Point, Test Point, SMD, 2mm square in package unknown from Manufacturer unknown 
TP4, // Test Point, Test Point, SMD, 2mm square in package unknown from Manufacturer unknown 
TP5, // Test Point, Test Point, SMD, 2mm square in package unknown from Manufacturer unknown 
TP7, // Test_Point_PTH_1mm_2mm, Test Point, through hole, 1mm/1.4mm in package unknown from Manufacturer unknown 
TP8, // Test_Point_PTH_1mm_2mm, Test Point, through hole, 1mm/1.4mm in package unknown from Manufacturer unknown 
TP9, // Test Point, Test Point, SMD, 2mm square in package unknown from Manufacturer unknown 
U1, // STM32C5A3ZGT6, No Description in package unknown from Manufacturer unknown 
U2, // STLINK-V3EC, MCU, ARM Cortex-M7 32-bit, 512KB Flash, 276KB RAM, With Crypto in BGA-176 from STMICROELECTRONICS 
U3, // ECMF2-40A100N6, IC, ESD protection and Common Filter High Speed serial Interfaces, 10.7 GHz in uQFN-6 from STMICROELECTRONICS 
U4, // ESD-TRANSIL, Diode, ESD TVS, 5V5, 100nA, 10V, 0201 in 0201 from STMICROELECTRONICS 
U6, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U7, // TPS259535DSG, IC, 2V7 to 18V, 4A, 34mR, eFuse with fast overvoltage protection in WSON-8 from TEXAS INSTRUMENTS 
U8, // STMPS2151STR, IC, Enhanced single channel power switches in SOT23-5 from STMICROELECTRONICS 
U9, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U11, // ST730M33R, LDO, 300mA, 28V, Low-dropout voltage, with 5uA quiescent current in SOT23-5 from STMICROELECTRONICS 
U12, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U13, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U14, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U15, // IC_LD39100PUx, No Description in package unknown from Manufacturer unknown 
U16, // LD1117S50TR, LDO, Adjustable and fixed low drop positive voltage regulator in SOT223-4 from STMICROELECTRONICS 
U17, // LAN8742A-CZ-TR, ETHERNET Transceiver, Small Footprint RMII, 10/100M, with HP Auto-MDIX and flexPWR technology in VQFN-24 from MICROCHIP 
U18, // USBLC6-4SC6, Diode, ESD protection, 5V25, 150nA, 10V, SOT23-6 in SOT23-6 from STMICROELECTRONICS 
U19, // KMS-1102NL, Discrete magnetic transformer module, 16 pins, SMT, 100 Base-TX in 9.4x12.7x5.97mm from DONGGUAN KEYOUDA ELECTRONIC TECHNOLOGY 
U20, // STEF05SGR, IC, Electronic fuse for 5V line, Vclamp 5V7, Vin max 25V in  TSOT23-8L from STMICROELECTRONICS 
U21, // PMD Transceiver IC, No Description in package unknown from Manufacturer unknown 
U22, // ECMF2-40A100N6, IC, ESD protection and Common Filter High Speed serial Interfaces, 10.7 GHz in uQFN-6 from STMICROELECTRONICS 
U23, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U24, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U25, // ESD-TRANSIL, Diode, ESD TVS, 5V5, 100nA, 10V, 0201 in 0201 from STMICROELECTRONICS 
U26, // MCP2562FD, IC, High-Speed CAN flexible data rate transceiver in 8-SOIC from TEXAS INSTRUMENTS 
U27, // ESD-TRANSIL-DUAL-BIDIR, Diode, ESD Transil, 36V, 100nA, 43V3, SOT323-3 in SOT323-3 from STMICROELECTRONICS 
U28, // IC_TJA1027TK, No Description in package unknown from Manufacturer unknown 
U29, // DIO_ESDLIN03-1BWY, No Description in package unknown from Manufacturer unknown 
U30, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U31, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U32, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U33, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U34, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U35, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U36, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U37, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
U38, // ESD-TRANSIL-BIDIR, Diode, TVS, 3V6, 100nA, 5V, 0201 in 0201 from STMICROELECTRONICS 
} component_reference_t;

//// Target STM32: STM32C5A3ZGT6 as U1

#define B1_1            PC_13	// PC13 (SW_BLUE_KSC721JLFS) 
#define B1_2            PC_13	// PC13 (SW_BLUE_KSC721JLFS) 
#define CN10_1          PC_9	// PC9 (Header 19x2) 
#define CN10_10         PF_14	// PF14 (Header 19x2) 
#define CN10_11         PA_5	// PA5 (Header 19x2) 
#define CN10_12         PA_12	// USB_P (Header 19x2) 
#define CN10_13         PA_6	// PA6 (Header 19x2) 
#define CN10_14         PA_11	// USB_N (Header 19x2) 
#define CN10_15         PA_7	// PA7 (Header 19x2) 
#define CN10_16         PB_12	// PB12 (Header 19x2) 
#define CN10_17         PB_5	// PB5 (Header 19x2) 
#define CN10_18         PB_1	// PB1 (Header 19x2) 
#define CN10_19         PC_6	// PC6 (Header 19x2) 
#define CN10_2          PC_8	// PC8 (Header 19x2) 
#define CN10_21         PA_9	// PA9 (Header 19x2) 
#define CN10_22         PF_13	// PF13 (Header 19x2) 
#define CN10_23         PA_8	// PA8 (Header 19x2) 
#define CN10_24         PF_12	// PF12 (Header 19x2) 
#define CN10_25         PB_10	// PB10 (Header 19x2) 
#define CN10_26         PB_15	// PB15 (Header 19x2) 
#define CN10_28         PB_14	// PB14 (Header 19x2) 
#define CN10_29         PA_0	// PA0 (Header 19x2) 
#define CN10_3          PB_6	// PB6 (Header 19x2) 
#define CN10_30         PB_13	// PB13 (Header 19x2) 
#define CN10_33         PA_10	// PA10 (Header 19x2) 
#define CN10_34         PE_14	// PE14 (Header 19x2) 
#define CN10_35         PD_5	// PD5 (Header 19x2) 
#define CN10_36         PD_4	// PD4 (Header 19x2) 
#define CN10_37         PD_6	// PD6 (Header 19x2) 
#define CN10_38         PD_3	// PD3 (Header 19x2) 
#define CN10_4          PC_7	// PC7 (Header 19x2) 
#define CN10_5          PB_7	// PB7 (Header 19x2) 
#define CN10_6          PF_15	// PF15 (Header 19x2) 
#define CN11_1          PG_2	// PG2 (Header 16x2) 
#define CN11_10         PE_5	// PE5 (Header 16x2) 
#define CN11_12         PE_6	// PE6 (Header 16x2) 
#define CN11_13         PF_1	// PF1 (Header 16x2) 
#define CN11_14         PF_2	// PF2 (Header 16x2) 
#define CN11_15         PF_0	// PF0 (Header 16x2) 
#define CN11_16         PH_15	// PH15 (Header 16x2) 
#define CN11_17         PD_1	// PD1 (Header 16x2) 
#define CN11_18         PF_3	// PF3 (Header 16x2) 
#define CN11_19         PF_4	// PF4 (Header 16x2) 
#define CN11_2          PF_6	// XSPI1_IO3 (Header 16x2) 
#define CN11_20         PG_1	// PG1 (Header 16x2) 
#define CN11_21         PG_0	// PG0 (Header 16x2) 
#define CN11_23         PE_1	// PE1 (Header 16x2) 
#define CN11_24         PD_7	// PD7 (Header 16x2) 
#define CN11_25         PG_9	// PG9 (Header 16x2) 
#define CN11_26         PG_15	// PG15 (Header 16x2) 
#define CN11_27         PG_10	// PG10 (Header 16x2) 
#define CN11_28         PG_12	// PG12 (Header 16x2) 
#define CN11_29         PH_3	// PH3 (Header 16x2) 
#define CN11_3          PG_3	// PG3 (Header 16x2) 
#define CN11_30         PG_13	// PG13 (Header 16x2) 
#define CN11_31         PD_9	// PD9 (Header 16x2) 
#define CN11_32         PG_11	// PG11 (Header 16x2) 
#define CN11_4          PF_7	// XSPI1_IO2 (Header 16x2) 
#define CN11_5          PE_2	// PE2 (Header 16x2) 
#define CN11_6          PF_8	// XSPI1_IO1 (Header 16x2) 
#define CN11_7          PE_3	// PE3 (Header 16x2) 
#define CN11_8          PF_9	// XSPI1_IO0 (Header 16x2) 
#define CN11_9          PE_4	// PE4 (Header 16x2) 
#define CN12_10         PF_11	// XSPI1_NCLK (Header 16x2) 
#define CN12_11         PD_12	// PD12 (Header 16x2) 
#define CN12_12         PD_13	// PD13 (Header 16x2) 
#define CN12_13         PD_11	// PD11 (Header 16x2) 
#define CN12_14         PD_14	// PD14 (Header 16x2) 
#define CN12_15         PE_15	// PE15 (Header 16x2) 
#define CN12_17         PE_12	// PE12 (Header 16x2) 
#define CN12_18         PD_15	// PD15 (Header 16x2) 
#define CN12_19         PD_8	// PD8 (Header 16x2) 
#define CN12_2          PE_11	// XSPI1_NCS1 (Header 16x2) 
#define CN12_20         PF_5	// PF5 (Header 16x2) 
#define CN12_21         PC_1	// PC1 (Header 16x2) 
#define CN12_22         PC_4	// PC4 (Header 16x2) 
#define CN12_23         PG_15	// PG14 (Header 16x2) 
#define CN12_24         PC_5	// PC5 (Header 16x2) 
#define CN12_26         PA_1	// PA1 (Header 16x2) 
#define CN12_27         PD_10	// PD10 (Header 16x2) 
#define CN12_28         PG_8	// PG8 (Header 16x2) 
#define CN12_29         PG_7	// PG7 (Header 16x2) 
#define CN12_3          PE_7	// XSPI1_IO4 (Header 16x2) 
#define CN12_30         PG_5	// PG5 (Header 16x2) 
#define CN12_31         PG_4	// PG4 (Header 16x2) 
#define CN12_32         PG_6	// PG6 (Header 16x2) 
#define CN12_4          PE_0	// XSPI1_NCS2 (Header 16x2) 
#define CN12_5          PE_8	// XSPI1_IO5 (Header 16x2) 
#define CN12_6          PB_2	// XSPI1_DQS0 (Header 16x2) 
#define CN12_7          PE_9	// XSPI1_IO6 (Header 16x2) 
#define CN12_8          PF_10	// XSPI1_CLK (Header 16x2) 
#define CN12_9          PE_10	// XSPI1_IO7 (Header 16x2) 
#define CN14_12         PG_15	// PG15 (CON_RJ45_KRJ-CB4.2GYZNL) 
#define CN19_16         PA_5	// PA5 (M2-Generic_Socket-KeyA) 
#define CN19_17         PA_7	// PA7 (M2-Generic_Socket-KeyA) 
#define CN19_18         PG_9	// PG9 (M2-Generic_Socket-KeyA) 
#define CN19_19         PA_6	// PA6 (M2-Generic_Socket-KeyA) 
#define CN19_21         PG_10	// PG10 (M2-Generic_Socket-KeyA) 
#define CN19_22         PE_11	// XSPI1_NCS1 (M2-Generic_Socket-KeyA) 
#define CN19_25         PB_2	// XSPI1_DQS0 (M2-Generic_Socket-KeyA) 
#define CN19_26         PE_9	// XSPI1_IO6 (M2-Generic_Socket-KeyA) 
#define CN19_27         PE_10	// XSPI1_IO7 (M2-Generic_Socket-KeyA) 
#define CN19_28         PE_8	// XSPI1_IO5 (M2-Generic_Socket-KeyA) 
#define CN19_31         PE_7	// XSPI1_IO4 (M2-Generic_Socket-KeyA) 
#define CN19_32         PF_6	// XSPI1_IO3 (M2-Generic_Socket-KeyA) 
#define CN19_34         PF_7	// XSPI1_IO2 (M2-Generic_Socket-KeyA) 
#define CN19_35         PF_8	// XSPI1_IO1 (M2-Generic_Socket-KeyA) 
#define CN19_37         PF_9	// XSPI1_IO0 (M2-Generic_Socket-KeyA) 
#define CN19_38         PG_8	// PG8 (M2-Generic_Socket-KeyA) 
#define CN19_40         PG_6	// PG6 (M2-Generic_Socket-KeyA) 
#define CN19_41         PF_10	// XSPI1_CLK (M2-Generic_Socket-KeyA) 
#define CN19_42         PG_7	// PG7 (M2-Generic_Socket-KeyA) 
#define CN19_43         PF_11	// XSPI1_NCLK (M2-Generic_Socket-KeyA) 
#define CN19_47         PE_10	// XSPI1_IO7 (M2-Generic_Socket-KeyA) 
#define CN19_49         PE_9	// XSPI1_IO6 (M2-Generic_Socket-KeyA) 
#define CN19_53         PE_8	// XSPI1_IO5 (M2-Generic_Socket-KeyA) 
#define CN19_55         PE_7	// XSPI1_IO4 (M2-Generic_Socket-KeyA) 
#define CN19_56         PB_2	// XSPI1_DQS0 (M2-Generic_Socket-KeyA) 
#define CN19_58         PF_0	// PF0 (M2-Generic_Socket-KeyA) 
#define CN19_59         PF_6	// XSPI1_IO3 (M2-Generic_Socket-KeyA) 
#define CN19_60         PF_1	// PF1 (M2-Generic_Socket-KeyA) 
#define CN19_61         PF_7	// XSPI1_IO2 (M2-Generic_Socket-KeyA) 
#define CN19_62         PG_5	// PG5 (M2-Generic_Socket-KeyA) 
#define CN19_65         PF_8	// XSPI1_IO1 (M2-Generic_Socket-KeyA) 
#define CN19_67         PF_9	// XSPI1_IO0 (M2-Generic_Socket-KeyA) 
#define CN19_71         PF_10	// XSPI1_CLK (M2-Generic_Socket-KeyA) 
#define CN19_73         PF_11	// XSPI1_NCLK (M2-Generic_Socket-KeyA) 
#define CN5_1           PA_9	// PA9 (Socket 10x1) 
#define CN5_10          PB_6	// PB6 (Socket 10x1) 
#define CN5_2           PC_6	// PC6 (Socket 10x1) 
#define CN5_3           PB_5	// PB5 (Socket 10x1) 
#define CN5_4           PA_7	// PA7 (Socket 10x1) 
#define CN5_5           PA_6	// PA6 (Socket 10x1) 
#define CN5_6           PA_5	// PA5 (Socket 10x1) 
#define CN5_9           PB_7	// PB7 (Socket 10x1) 
#define CN7_1           PC_10	// PC10 (Header 19x2) 
#define CN7_10          PB_8	// PB8 (Header 19x2) 
#define CN7_11          PA_3	// PA3 (Header 19x2) 
#define CN7_2           PC_11	// PC11 (Header 19x2) 
#define CN7_21          PD_0	// PD0 (Header 19x2) 
#define CN7_23          PC_13	// PC13 (Header 19x2) 
#define CN7_26          PB_9	// PB9 (Header 19x2) 
#define CN7_28          PH_4	// PH4 (Header 19x2) 
#define CN7_3           PC_12	// PC12 (Header 19x2) 
#define CN7_30          PH_5	// PH5 (Header 19x2) 
#define CN7_32          PA_4	// PA4 (Header 19x2) 
#define CN7_34          PB_0	// PB0 (Header 19x2) 
#define CN7_35          PC_2	// PC2 (Header 19x2) 
#define CN7_36          PE_13	// PE13 (Header 19x2) 
#define CN7_37          PC_3	// PC3 (Header 19x2) 
#define CN7_38          PC_0	// PC0 (Header 19x2) 
#define CN7_4           PD_2	// PD2 (Header 19x2) 
#define CN7_9           PA_2	// PA2 (Header 19x2) 
#define CN8_1           PH_4	// PH4 (Socket 6x1) 
#define CN8_2           PH_5	// PH5 (Socket 6x1) 
#define CN8_3           PA_4	// PA4 (Socket 6x1) 
#define CN8_4           PB_0	// PB0 (Socket 6x1) 
#define CN8_5           PE_13	// PE13 (Socket 6x1) 
#define CN8_6           PC_0	// PC0 (Socket 6x1) 
#define CN9_1           PD_6	// PD6 (Socket 8x1) 
#define CN9_2           PD_5	// PD5 (Socket 8x1) 
#define CN9_3           PA_10	// PA10 (Socket 8x1) 
#define CN9_5           PA_0	// PA0 (Socket 8x1) 
#define CN9_7           PB_10	// PB10 (Socket 8x1) 
#define CN9_8           PA_8	// PA8 (Socket 8x1) 
#define LD2_2           PG_1	// PG1 (LED_red) 
#define LD3_2           PG_2	// PG2 (LED_blue) 
#define SB10_1          PA_11	// USB_FS_N  
#define SB10_2          PA_11	// USB_N  
#define SB11_1          PA_2	// PA2  
#define SB11_2          PA_2	// DBGIN_VCP_TX  
#define SB12_1          PA_3	// PA3  
#define SB12_2          PA_3	// DBGIN_VCP_RX  
#define SB154_1         PE_11	// PE11  
#define SB154_2         PE_11	// XSPI1_NCS1  
#define SB155_1         PE_10	// PE10  
#define SB155_2         PE_10	// XSPI1_IO7  
#define SB156_1         PE_9	// PE9  
#define SB156_2         PE_9	// XSPI1_IO6  
#define SB157_1         PE_8	// PE8  
#define SB157_2         PE_8	// XSPI1_IO5  
#define SB158_1         PE_7	// PE7  
#define SB158_2         PE_7	// XSPI1_IO4  
#define SB159_1         PF_11	// XSPI1_NCLK  
#define SB159_2         PF_11	// PF11  
#define SB160_1         PB_2	// PB2  
#define SB160_2         PB_2	// XSPI1_DQS0  
#define SB161_1         PE_0	// PE0  
#define SB161_2         PE_0	// XSPI1_NCS2  
#define SB163_1         PF_6	// XSPI1_IO3  
#define SB163_2         PF_6	// PF6  
#define SB164_1         PF_7	// XSPI1_IO2  
#define SB164_2         PF_7	// PF7  
#define SB165_1         PF_8	// XSPI1_IO1  
#define SB165_2         PF_8	// PF8  
#define SB166_1         PF_9	// XSPI1_IO0  
#define SB166_2         PF_9	// PF9  
#define SB167_1         PF_10	// XSPI1_CLK  
#define SB167_2         PF_10	// PF10  
#define SB17_1          PE_2	// TRACE_CLK  
#define SB17_2          PE_2	// PE2  
#define SB18_1          PE_3	// PE3  
#define SB18_2          PE_3	// TRACE_D0  
#define SB19_1          PE_4	// PE4  
#define SB19_2          PE_4	// TRACE_D1  
#define SB1_1           PC_14	// PC14_OSC32_IN  
#define SB20_1          PE_5	// PE5  
#define SB20_2          PE_5	// TRACE_D2  
#define SB21_1          PE_6	// PE6  
#define SB21_2          PE_6	// TRACE_D3  
#define SB23_1          PC_5	// PC5  
#define SB23_2          PC_5	// RMII_RXD1  
#define SB24_1          PC_1	// RMII_MDC  
#define SB24_2          PC_1	// PC1  
#define SB25_1          PC_4	// PC4  
#define SB25_2          PC_4	// RMII_RXD0  
#define SB26_1          PD_1	// PD1  
#define SB26_2          PD_1	// RMII_CRS_DV  
#define SB27_1          PA_1	// PA1  
#define SB27_2          PA_1	// RMII_REF_CLK  
#define SB28_1          PE_12	// RMII_MDIO  
#define SB28_2          PE_12	// PE12  
#define SB29_1          PE_15	// VBUS_DETECT  
#define SB29_2          PE_15	// PE15  
#define SB2_1           PC_15	// PC15_OSC32_OUT  
#define SB31_1          PG_11	// PG11  
#define SB31_2          PG_11	// RMII_TX_EN  
#define SB32_1          PG_13	// PG13  
#define SB32_2          PG_13	// RMII_TXD0  
#define SB33_1          PG_12	// PG12  
#define SB33_2          PG_12	// RMII_TXD1  
#define SB35_1          PD_9	// T1S_TX  
#define SB35_2          PD_9	// PD9  
#define SB36_1          PD_10	// T1S_ED  
#define SB36_2          PD_10	// PD10  
#define SB37_1          PD_8	// T1S_RX  
#define SB37_2          PD_8	// PD8  
#define SB38_1          PG_15	// NRST  
#define SB38_2          PG_15	// PG14  
#define SB39_1          PG_15	// NRST  
#define SB39_2          PG_15	// PG15  
#define SB3_1           PH_0	// PH0_OSC_IN  STRANGE HERE
#define SB42_1          PE_0	// XSPI1_NCS2  
#define SB43_1          PE_0	// XSPI1_NCS2  
#define SB45_1          PE_11	// XSPI1_NCS1  
#define SB46_1          PB_8	// PB8  
#define SB46_2          PB_8	// FDCAN_RX  
#define SB47_1          PB_9	// PB9  
#define SB47_2          PB_9	// FDCAN_TX  
#define SB48_1          PC_8	// PC8  
#define SB48_2          PC_8	// LIN_TX  
#define SB49_1          PC_9	// PC9  
#define SB49_2          PC_9	// LIN_RX  
#define SB4_1           PH_1	// PH1_OSC_OUT  
#define SB50_1          PD_0	// PD0  
#define SB50_2          PD_0	// FDCAN_STBY  
#define SB51_1          PF_5	// LIN_SLPN  
#define SB51_2          PF_5	// PF5  
#define SB5_1           PH_0	// PH0_OSC_IN  
#define SB7_1           PG_0	// PG0  
#define SB8_1           PA_5	// PA5  
#define SB8_2           PA_5	// NRST  
#define SB9_1           PA_12	// USB_FS_P  
#define SB9_2           PA_12	// USB_P  
#define TP2_1           PD_9	// T1S_TX (Test Point) 
#define TP3_1           PD_8	// T1S_RX (Test Point) 
#define TP4_1           PD_10	// T1S_ED (Test Point) 
#define U13_1           PC_13	// PC13 (ESD-TRANSIL-BIDIR) 
#define U17_12          PE_12	// RMII_MDIO (LAN8742A-CZ-TR) 
#define U17_13          PC_1	// RMII_MDC (LAN8742A-CZ-TR) 
#define U17_2           PG_15	// NRST (LAN8742A-CZ-TR) 
#define U1_1            PE_2	// TRACE_CLK (STM32C5A3ZGT6) 
#define U1_10           PF_0	// PF0 (STM32C5A3ZGT6) 
#define U1_100          PA_8	// PA8 (STM32C5A3ZGT6) 
#define U1_101          PA_9	// PA9 (STM32C5A3ZGT6) 
#define U1_102          PA_10	// PA10 (STM32C5A3ZGT6) 
#define U1_103          PA_11	// USB_FS_N (STM32C5A3ZGT6) 
#define U1_104          PA_12	// USB_FS_P (STM32C5A3ZGT6) 
#define U1_106          PH_3	// PH3 (STM32C5A3ZGT6) 
#define U1_11           PF_1	// PF1 (STM32C5A3ZGT6) 
#define U1_111          PC_10	// PC10 (STM32C5A3ZGT6) 
#define U1_112          PC_11	// PC11 (STM32C5A3ZGT6) 
#define U1_113          PC_12	// PC12 (STM32C5A3ZGT6) 
#define U1_114          PD_0	// PD0 (STM32C5A3ZGT6) 
#define U1_115          PD_1	// PD1 (STM32C5A3ZGT6) 
#define U1_116          PD_2	// PD2 (STM32C5A3ZGT6) 
#define U1_117          PD_3	// PD3 (STM32C5A3ZGT6) 
#define U1_118          PD_4	// PD4 (STM32C5A3ZGT6) 
#define U1_119          PD_5	// PD5 (STM32C5A3ZGT6) 
#define U1_12           PF_2	// PF2 (STM32C5A3ZGT6) 
#define U1_122          PD_6	// PD6 (STM32C5A3ZGT6) 
#define U1_123          PD_7	// PD7 (STM32C5A3ZGT6) 
#define U1_124          PG_9	// PG9 (STM32C5A3ZGT6) 
#define U1_125          PG_10	// PG10 (STM32C5A3ZGT6) 
#define U1_126          PG_11	// PG11 (STM32C5A3ZGT6) 
#define U1_127          PG_12	// PG12 (STM32C5A3ZGT6) 
#define U1_128          PG_13	// PG13 (STM32C5A3ZGT6) 
#define U1_129          PG_15	// PG14 (STM32C5A3ZGT6) 
#define U1_13           PF_3	// PF3 (STM32C5A3ZGT6) 
#define U1_132          PG_15	// PG15 (STM32C5A3ZGT6) 
#define U1_135          PB_5	// PB5 (STM32C5A3ZGT6) 
#define U1_136          PB_6	// PB6 (STM32C5A3ZGT6) 
#define U1_137          PB_7	// PB7 (STM32C5A3ZGT6) 
#define U1_139          PB_8	// PB8 (STM32C5A3ZGT6) 
#define U1_14           PF_4	// PF4 (STM32C5A3ZGT6) 
#define U1_140          PB_9	// PB9 (STM32C5A3ZGT6) 
#define U1_141          PE_0	// PE0 (STM32C5A3ZGT6) 
#define U1_142          PE_1	// PE1 (STM32C5A3ZGT6) 
#define U1_15           PF_5	// PF5 (STM32C5A3ZGT6) 
#define U1_18           PF_6	// PF6 (STM32C5A3ZGT6) 
#define U1_19           PF_7	// PF7 (STM32C5A3ZGT6) 
#define U1_2            PE_3	// TRACE_D0 (STM32C5A3ZGT6) 
#define U1_20           PF_8	// PF8 (STM32C5A3ZGT6) 
#define U1_21           PF_9	// PF9 (STM32C5A3ZGT6) 
#define U1_22           PF_10	// PF10 (STM32C5A3ZGT6) 
#define U1_23           PH_0	// PH0_OSC_IN (STM32C5A3ZGT6) 
#define U1_24           PH_1	// PH1_OSC_OUT (STM32C5A3ZGT6) 
#define U1_26           PC_0	// PC0 (STM32C5A3ZGT6) 
#define U1_27           PC_1	// PC1 (STM32C5A3ZGT6) 
#define U1_28           PC_2	// PC2 (STM32C5A3ZGT6) 
#define U1_29           PC_3	// PC3 (STM32C5A3ZGT6) 
#define U1_3            PE_4	// TRACE_D1 (STM32C5A3ZGT6) 
#define U1_30           PH_4	// PH4 (STM32C5A3ZGT6) 
#define U1_33           PH_5	// PH5 (STM32C5A3ZGT6) 
#define U1_34           PA_0	// PA0 (STM32C5A3ZGT6) 
#define U1_35           PA_1	// PA1 (STM32C5A3ZGT6) 
#define U1_36           PA_2	// DBGIN_VCP_TX (STM32C5A3ZGT6) 
#define U1_37           PA_3	// DBGIN_VCP_RX (STM32C5A3ZGT6) 
#define U1_4            PE_5	// TRACE_D2 (STM32C5A3ZGT6) 
#define U1_40           PA_4	// PA4 (STM32C5A3ZGT6) 
#define U1_41           PA_5	// PA5 (STM32C5A3ZGT6) 
#define U1_42           PA_6	// PA6 (STM32C5A3ZGT6) 
#define U1_43           PA_7	// PA7 (STM32C5A3ZGT6) 
#define U1_44           PC_4	// PC4 (STM32C5A3ZGT6) 
#define U1_45           PC_5	// PC5 (STM32C5A3ZGT6) 
#define U1_46           PB_0	// PB0 (STM32C5A3ZGT6) 
#define U1_47           PB_1	// PB1 (STM32C5A3ZGT6) 
#define U1_48           PB_2	// PB2 (STM32C5A3ZGT6) 
#define U1_49           PF_11	// PF11 (STM32C5A3ZGT6) 
#define U1_5            PE_6	// TRACE_D3 (STM32C5A3ZGT6) 
#define U1_50           PF_12	// PF12 (STM32C5A3ZGT6) 
#define U1_53           PF_13	// PF13 (STM32C5A3ZGT6) 
#define U1_54           PF_14	// PF14 (STM32C5A3ZGT6) 
#define U1_55           PF_15	// PF15 (STM32C5A3ZGT6) 
#define U1_56           PG_0	// PG0 (STM32C5A3ZGT6) 
#define U1_57           PG_1	// PG1 (STM32C5A3ZGT6) 
#define U1_58           PE_7	// PE7 (STM32C5A3ZGT6) 
#define U1_59           PE_8	// PE8 (STM32C5A3ZGT6) 
#define U1_6            PH_15	// PH15 (STM32C5A3ZGT6) 
#define U1_60           PE_9	// PE9 (STM32C5A3ZGT6) 
#define U1_63           PE_10	// PE10 (STM32C5A3ZGT6) 
#define U1_64           PE_11	// PE11 (STM32C5A3ZGT6) 
#define U1_65           PE_12	// PE12 (STM32C5A3ZGT6) 
#define U1_66           PE_13	// PE13 (STM32C5A3ZGT6) 
#define U1_67           PE_14	// PE14 (STM32C5A3ZGT6) 
#define U1_68           PE_15	// PE15 (STM32C5A3ZGT6) 
#define U1_69           PB_10	// PB10 (STM32C5A3ZGT6) 
#define U1_7            PC_13	// PC13 (STM32C5A3ZGT6) 
#define U1_73           PB_12	// PB12 (STM32C5A3ZGT6) 
#define U1_74           PB_13	// PB13 (STM32C5A3ZGT6) 
#define U1_75           PB_14	// PB14 (STM32C5A3ZGT6) 
#define U1_76           PB_15	// PB15 (STM32C5A3ZGT6) 
#define U1_77           PD_8	// PD8 (STM32C5A3ZGT6) 
#define U1_78           PD_9	// PD9 (STM32C5A3ZGT6) 
#define U1_79           PD_10	// PD10 (STM32C5A3ZGT6) 
#define U1_8            PC_14	// PC14_OSC32_IN (STM32C5A3ZGT6) 
#define U1_80           PD_11	// PD11 (STM32C5A3ZGT6) 
#define U1_81           PD_12	// PD12 (STM32C5A3ZGT6) 
#define U1_82           PD_13	// PD13 (STM32C5A3ZGT6) 
#define U1_85           PD_14	// PD14 (STM32C5A3ZGT6) 
#define U1_86           PD_15	// PD15 (STM32C5A3ZGT6) 
#define U1_87           PG_2	// PG2 (STM32C5A3ZGT6) 
#define U1_88           PG_3	// PG3 (STM32C5A3ZGT6) 
#define U1_89           PG_4	// PG4 (STM32C5A3ZGT6) 
#define U1_9            PC_15	// PC15_OSC32_OUT (STM32C5A3ZGT6) 
#define U1_90           PG_5	// PG5 (STM32C5A3ZGT6) 
#define U1_91           PG_6	// PG6 (STM32C5A3ZGT6) 
#define U1_92           PG_7	// PG7 (STM32C5A3ZGT6) 
#define U1_93           PG_8	// PG8 (STM32C5A3ZGT6) 
#define U1_96           PC_6	// PC6 (STM32C5A3ZGT6) 
#define U1_97           PC_7	// PC7 (STM32C5A3ZGT6) 
#define U1_98           PC_8	// PC8 (STM32C5A3ZGT6) 
#define U1_99           PC_9	// PC9 (STM32C5A3ZGT6) 
#define U21_1           PD_9	// T1S_TX (PMD Transceiver IC) 
#define U21_3           PD_10	// T1S_ED (PMD Transceiver IC) 
#define U21_4           PD_8	// T1S_RX (PMD Transceiver IC) 
#define U22_5           PA_11	// USB_FS_N (ECMF2-40A100N6) 
#define U22_6           PA_12	// USB_FS_P (ECMF2-40A100N6) 
#define U26_1           PB_9	// FDCAN_TX (MCP2562FD) 
#define U26_4           PB_8	// FDCAN_RX (MCP2562FD) 
#define U26_8           PD_0	// FDCAN_STBY (MCP2562FD) 
#define U28_1           PC_9	// LIN_RX (IC_TJA1027TK) 
#define U28_2           PF_5	// LIN_SLPN (IC_TJA1027TK) 
#define U28_4           PC_8	// LIN_TX (IC_TJA1027TK) 

#endif
/*
Pre-Databrief: 
Connector       : Low profile disconnectable style connector (JST Header 4x1)
Connector       : Socket, 10x1, 2.54mm, VR, TH, T=8.51mm/10mm (SAMTEC Socket 10x1)
Connector       : Socket, 6x1, 2.54mm, VR, TH, T=8.51mm/10mm (SAMTEC Socket 6x1)
Connector       : Socket, 8x1, 2.54mm, VR, TH, T=8.51mm/10mm (SAMTEC Socket 8x1)
Connector       : Socket, 8x1, 2.54mm, VR, TH, T=8.51mm/10mm (SAMTEC Socket 8x1)
Connector       : USB_TypeC, 24 pins, RA, SMD, T=2.96mm (AMPHENOL CS USB_TYPE_C_Receptacle)
Connector       : USB_TypeC, 24 pins, RA, SMD, T=2.96mm (AMPHENOL CS USB_TYPE_C_Receptacle)
Display         : LED Bicolor, Red/Green, 2V, 20mA, 4-PLCC (WURTH ELEKTRONIK LED_BICOLOR)
Display         : LED Bicolor, Red/Green, 2V, 20mA, 4-PLCC (WURTH ELEKTRONIK LED_BICOLOR)
Display         : LED, Blue, VF: Min=2.5V, Max=3.1V, 10mA, 0603 (EVERLIGHT LED_blue)
Display         : LED, Green, 2V, 20mA, 0603 (EVERLIGHT LED_green)
Display         : LED, Green, 2V, 20mA, 0603 (EVERLIGHT LED_green)
Display         : LED, Green, 2V, 20mA, 0603 (EVERLIGHT LED_green)
Display         : LED, Red, 2V35, 20mA, 0603 (EVERLIGHT LED_red)
IC              : Discrete magnetic transformer module, 16 pins, SMT, 100 Base-TX (DONGGUAN KEYOUDA ELECTRONIC TECHNOLOGY KMS-1102NL)
IC              : ETHERNET Transceiver, Small Footprint RMII, 10/100M, with HP Auto-MDIX and flexPWR technology (MICROCHIP LAN8742A-CZ-TR)
IC              : IC, 2V7 to 18V, 4A, 34mR, eFuse with fast overvoltage protection (TEXAS INSTRUMENTS TPS259535DSG)
IC              : IC, Electronic fuse for 5V line, Vclamp 5V7, Vin max 25V (STMICROELECTRONICS STEF05SGR)
IC              : IC, Enhanced single channel power switches (STMICROELECTRONICS STMPS2151STR)
IC              : IC, High-Speed CAN flexible data rate transceiver (TEXAS INSTRUMENTS MCP2562FD)
IC              : MCU, ARM Cortex-M7 32-bit, 512KB Flash, 276KB RAM, With Crypto (STMICROELECTRONICS STLINK-V3EC)
Misc            : Switch tactile, SPST-NO, 32V, 50mA, 2.8x4.6mm (C&K SW-PUSH-CMS_KMR2_BLACK)
Misc            : Switch tactile, SPST-NO, 32V, 50mA, 6.2x6.2mm (C&K SW_BLACK_KSC321JLFS)
Misc            : Switch tactile, SPST-NO, 32V, 50mA, 6.2x6.2mm (C&K SW_BLUE_KSC721JLFS)
Misc            : Test Point, SMD, 2mm square (Manufacturer unknown Test Point)
Misc            : Test Point, SMD, 2mm square (Manufacturer unknown Test Point)
Misc            : Test Point, SMD, 2mm square (Manufacturer unknown Test Point)
Misc            : Test Point, SMD, 2mm square (Manufacturer unknown Test Point)
Misc            : Test Point, SMD, 2mm square (Manufacturer unknown Test Point)
Misc            : Test Point, SMD, 2mm square (Manufacturer unknown Test Point)
Misc            : Test Point, through hole, 1mm/1.4mm (Manufacturer unknown Test_Point_PTH_1mm_2mm)
Misc            : Test Point, through hole, 1mm/1.4mm (Manufacturer unknown Test_Point_PTH_1mm_2mm)
part type unknown: No Description (Manufacturer unknown CON_RJ45_KRJ-CB4.2GYZNL)
part type unknown: No Description (Manufacturer unknown DIO_ESDLIN03-1BWY)
part type unknown: No Description (Manufacturer unknown IC_LD39100PUx)
part type unknown: No Description (Manufacturer unknown IC_TJA1027TK)
part type unknown: No Description (Manufacturer unknown M2-Generic_Socket-KeyA)
part type unknown: No Description (Manufacturer unknown PMD Transceiver IC)
part type unknown: No Description (Manufacturer unknown STM32C5A3ZGT6)
*/

