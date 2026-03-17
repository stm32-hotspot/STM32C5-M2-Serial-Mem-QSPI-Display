/**
  ******************************************************************************
  * @file           : M2SM_EEP_PNP.c
  * @brief          : Defines the I2C EEPROM mapping in M2/SerialMem add-on board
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
#include "SerialMem.h"
//#include "M24256D.h"
#include "M2SM_EEP_PNP.h"


/*
 uint8_t VerRev[2];
  char  CPN[16]; // board order code
  char  FG[16]; // board version code
  uint16_t Vmin_Vin_x100; // incoming power supply acceptable voltage
  uint16_t Vmax_Vin_x100;
  uint16_t Vout_x100; // Vout value if 0 = no regulator, vout = vin

  uint8_t PopulatedMemoryCount; // 0..4 max from D0+ this tells how many valid xspi memory slots
  uint8_t MaxMemoryCount; // 0..4 max how many xspi memories can be populated
  uint8_t JEDEC_MemA[4];
  uint8_t JEDEC_MemB[4];

  uint8_t JEDEC_MemC[4];
  uint8_t JEDEC_MemD[4];
  uint8_t Clock_MHz_Min;
  uint8_t Clock_MHz_Max; // 56 bytes used
  
  uint32_t Reserved1;
  uint32_t Reserved2;
*/

M2SM_ID_INFO_t M2SM_INFO =  {
  
  .VerRev = { 0x01, 0x00 },
  
//  0123456701234567 [16 char max]
// "B-M2MEM-PACK1";
// "MB1927-33BA-C01"; MX25LM51245G
// "MB1927-18BA-C01";
// "MB1928-33LA-C01";
// "MB1928-33LB-C01";
// "MB1928-18LA-C01";  M95P32 1V8
  
  //.CPN = "MB1928-18LA-C01", // board order code M95P32 SO8 1 populated
  //.CPN = "MB1927-33BA-C01", // board order code MX25 3V3 BGA 1 populated
  .CPN = "MB1928-33LB-C01", // board order code WB 3V3 SO 1 populated
  //.CPN = "MB1927-18BA-C01", // board order code MX25 1V8 BGA 1 populated
  .FG =  "V0.1", // board version code
  .Vmin_Vin_x100 = 270, // incoming power supply acceptable voltage
  .Vmax_Vin_x100 = 360,
  .PopulatedMemoryCount = 1, // 0..4 max from D0+ this tells how many valid xspi memory slots
  .MaxMemoryCount = 2, // 0..4 max how many xspi memories can be populated
  .JEDEC_MemA =  {0xC2, 0x85, 0x3A, 0x00 }, // this correspond to D0..D3 The last byte meaning is TBD
  .JEDEC_MemB = { 0, 0, 0, 0 }, // this correspond to D4..D7
  .JEDEC_MemC = { 0, 0, 0, 0 }, // this correspond to D8..D11
  .JEDEC_MemD = { 0, 0, 0, 0 }, // this correspond to D12..D15
  .Clock_MHz_Min = 25,
  .Clock_MHz_Max = 133,
//  .Reserved1 = 0,
//  .Reserved2 = 0,
  // we will fill later the rest
} ;

int8_t volatile debug_fork = 0;
uint8_t M2SM_Detected = 0;

uint8_t EEP_Data1kbyte[1024]; // the buffer to read 1k piece

uint8_t M2SM_IsBoardDetected(I2C_SlaveDevice_t* pD) {
  
 return I2C_MasterIO_IsSlavePresent(pD);
}



int8_t M2SM_EEP_Read1kbyte(EEP_t* pEEP, EEP_Info_Bases_t Adr) {
  
  
  return EEP_ReadBytes (pEEP, Adr, EEP_Data1kbyte, 1024);
}


int8_t M2SM_EEP_Write1kbyte(EEP_t* pEEP, EEP_Info_Bases_t Adr) {
  
  EEP_ReadID(pEEP); // if answering
  return EEP_WriteBytes (pEEP, Adr, EEP_Data1kbyte, 1024);
}

void M2SM_EEP_PNP_init(EEP_t* pEEP) {
  
  // nothing to do ?
  M2SM_Detected = 0; // memory is not detected
}



uint16_t EEPROM_BASE = M2SM_INFO_BASE;
extern SerialMemGlobalInfo_t SerialMemGlobalInfo;

void M2SM_EEP_PNP_polling(EEP_t* pEEP) {
  
#if 0 //def gM2SM_M24256D
  uint8_t detected = 0;
  if(detected = M2SM_IsBoardDetected(&gM2SM_M24256D))
    NOPs(1); // EEP detected
    if(detected = M2SM_IsBoardDetected(&gM2SM_M24256D_ID)) // does it has the ID OTP page option?
      NOPs(2);

  
  if(1) {//(M2SM_Detected == 0) && (detected!=0)) {
    
/*
M2SM_INFO_BASE = 0x2000, // Board information
M2SM_MEMA_BASE = 0x2400, // Memory A information (data 0..3+)
M2SM_MEMB_BASE = 0x2800, // Memory B infromation (data 4..7+)
M2SM_MEMC_BASE = 0x2C00, // Memory C information (data 8..11+)
M2SM_MEMD_BASE = 0x3000, // Memory D information (data 12..15)
M2SM_SPI_BASE = 0x3400,  // SPI devices information
M2SM_I2C_BASE = 0x3800,  // I2C devices information
M2SM_RESERVED_BASE = 0x3C00, // 0x7C00 Reserved
*/    
   
    // one time detection

    EEP_ReadID(pEEP); // if answering
    CopyFromToByteSize (pEEP->ID_Page, &M2SM_INFO, sizeof(M2SM_ID_INFO_t));
    
    M2SM_EEP_Read1kbyte(pEEP,M2SM_INFO_BASE);
    CopyFromToByteSize (EEP_Data1kbyte, &SerialMemGlobalInfo, sizeof(SerialMemGlobalInfo_t));
    M2SM_EEP_Read1kbyte(pEEP,M2SM_MEMA_BASE);
    CopyFromToByteSize (EEP_Data1kbyte, &SerialMemGlobalInfo, sizeof(SerialMemGlobalInfo_t));
    M2SM_EEP_Read1kbyte(pEEP,M2SM_MEMB_BASE);
    CopyFromToByteSize (EEP_Data1kbyte, &SerialMemGlobalInfo, sizeof(SerialMemGlobalInfo_t));
    M2SM_EEP_Read1kbyte(pEEP,M2SM_MEMC_BASE);
    CopyFromToByteSize (EEP_Data1kbyte, &SerialMemGlobalInfo, sizeof(SerialMemGlobalInfo_t));
    M2SM_EEP_Read1kbyte(pEEP,M2SM_MEMD_BASE);
    CopyFromToByteSize (EEP_Data1kbyte, &SerialMemGlobalInfo, sizeof(SerialMemGlobalInfo_t));
    M2SM_EEP_Read1kbyte(pEEP,M2SM_SPI_BASE);    
    M2SM_EEP_Read1kbyte(pEEP,M2SM_I2C_BASE);    
    M2SM_EEP_Read1kbyte(pEEP,M2SM_RESERVED_BASE);    
  }
    
  switch(debug_fork) { // code which you can only run manually with debug mode and breakpoint

    // ID PAGE
  case 1:
    EEP_ReadID(pEEP);
    break;
  case 2: // To read easily the ID page
    CopyFromToByteSize (pEEP->ID_Page, &M2SM_INFO, sizeof(M2SM_ID_INFO_t));
    break;
  case 3: // To prepare for write ID page
    CopyFromToByteSize (&M2SM_INFO, pEEP->ID_Page, sizeof(M2SM_ID_INFO_t));
    EEP_WriteID(pEEP);
    break;

    // BOARD INFO = ID PAGE FOR NOW
  case 5:
    M2SM_EEP_Read1kbyte(pEEP, M2SM_INFO_BASE);
    break;
  case 6: // To read easily the ID page
    CopyFromToByteSize (EEP_Data1kbyte, &M2SM_INFO, sizeof(M2SM_ID_INFO_t));
    break;
  case 7: // To prepare for write ID page
    CopyFromToByteSize (&M2SM_INFO, EEP_Data1kbyte, sizeof(M2SM_ID_INFO_t));
    M2SM_EEP_Write1kbyte(pEEP,M2SM_INFO_BASE);
    break;
    
    // MEMORY A PAGE INFO
  case 9:
    M2SM_EEP_Read1kbyte(pEEP, M2SM_MEMA_BASE);
    break;
  case 10: // To read easily the ID page
    CopyFromToByteSize (EEP_Data1kbyte, &SerialMemGlobalInfo, sizeof(SerialMemGlobalInfo_t));
    break;
  case 11: // To prepare for write ID page
    CopyFromToByteSize (&SerialMemGlobalInfo, EEP_Data1kbyte, sizeof(SerialMemGlobalInfo_t));
    M2SM_EEP_Write1kbyte(pEEP,M2SM_MEMA_BASE);
    break;    

  case 12:
    EEP_ReadID(pEEP);
    M2SM_EEP_Read1kbyte(pEEP, M2SM_MEMA_BASE);
    break;
  case 13:
    CopyFromToByteSize (&M2SM_INFO, EEP_Data1kbyte, sizeof(M2SM_ID_INFO_t));
    M2SM_EEP_Write1kbyte(pEEP,M2SM_INFO_BASE);
    CopyFromToByteSize (&SerialMemGlobalInfo, EEP_Data1kbyte, sizeof(SerialMemGlobalInfo_t));
    M2SM_EEP_Write1kbyte(pEEP,M2SM_MEMA_BASE);
    CopyFromToByteSize (&M2SM_INFO, pEEP->ID_Page, sizeof(M2SM_ID_INFO_t));
    EEP_WriteID(pEEP);
    break;
  };
  
#endif  
  
}




void M2SM_LED_UpdateStatus(uint8_t LED_RedOn, uint8_t LED_GreenOn) {
  /*
  if(LED_RedOn)
    BriskBlinkTimedLED(10, 500, 500, 5 );

  if(LED_GreenOn)
    BriskBlinkTimedLED(11, 500, 500, 5 );
  */
//BriskBlinkTimedLED(uint8_t index, uint16_t Blink_Period_ms, uint16_t Blink_OffTime_ms, uint8_t Blink_Countdown );  
}

// 

