/**
  ******************************************************************************
  * @file           : M2SM_QSPI_DISPLAY.c
  * @brief          : Specific code to drive a QSPI Display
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
// SerialMemory Description Structure
// QSPI DISPLAY TST018QVBS-19C = ST77916 + CF4320M
// https://www.tslcd.com/exciting-news-team-source-display-have-become-the-official-partners-of-stmicroelectronics-and-digikey_n150
// http://www.tslcd.com
// Best TSD 1.8 Inch Round TFT LCD 360 X (RGB) × 360 Resolution Suppliers,High End TSD 1.8 Inch Round TFT LCD 360 X (RGB) × 360 Resolution
// https://www.tslcd.com/tsd-1-8-inch-round-tft-lcd-360-x-rgb-360-resolution_p1092.html
#include "M2SM_QSPI_DISPLAY.h"

// 1 bit STR, 8 bit STR is working. 8 bit DTR returns de-orderely data. debug time exceeded.
extern hal_xspi_handle_t/*XSPI_HandleTypeDef*/ hxspi1;
// These contain a memory description from datasheet


SerialMemGlobalInfo_t SerialMemGlobalInfo =
{
  // Names, part number, manufacturer. We support reset, fast SDR, fast DDR, impedence tune
  .CPN = "TST018QVBS-19C",
  .ManufacturerName = "TSD",
  .MemoryType = DISPLAY_Type, // SFDP, Flash, Sector erase, Page write model
  .JEDEC_ID = {0x00, 0x00, 0x00 },
  .Support_Features = {         
                      .SFDP_Supported = 0,
                      .JEDEC_ID_Supported = 0, 
                      .SDR_1bit_Supported = 1,
                      .SDR_4bit_Supported = 1,
                      .DQS_Supported = 0,
                      .WAITSTATES_Tuning_Supported = 0,
                      .IMPEDANCE_Tuning_Supported = 0,
                      },
  .WaitStateVsMHzVsXDR = { {0, 50, 50}, {0, 50, 50} },
  
  .MaxFreq_MHz = 50,       // 
  .Vmin_V_x100 = 270,
  .Vmax_V_x100 = 360,
  
  .SizekByte = 65536, // -1 not available
  .BlockSizeByte = 1024*64L,   // -1 not available
  .SectorSizeByte = -1,  // -1 not available
  .PageSizeByte = -1,    // -1 not available
  .ChosenErasableAreaByteSize = 4096, // sector size chosen here
  .RecommendedMinDataWriteChunkCRCSize = 16,
  .ErasedByteValue = 0xFF,

  .PresetValues32b = {  0x00000000, // 0 // SR same index as register's, put 0 if unused
                        0x00000001, // 1 // CR
  },
  
  // put here wait states table
  .SR_WEL_MaskVal = 0x02, // set 1 to activate latch
  .SR_WIP_MaskVal = 0x01, // set 1 when memory is busy
  .SDR1BIT_MaskVal = 0,
  .SRDWideBIT_MaskVal = 0,
  .DDR_MaskVal = 0,
  .IMPEDENCE_MaskVal = 0x07,
  .IMPEDENCE_RegIndex = 1, // CR bit 2..0 default 111 24 ohm... 000 146 ohms
  .DummyCycle_MaskVal = 0x07,
  .DummyCycle_RegIndex = 5, // CR2_300
} ;


// Let's do macronix first to understand what we need to get functionality out.
// These will eventually become part of the serialMEM.c (and depending on M2/SerialMem memory board topology, up to 4 memories can be supported)
hal_xspi_regular_cmd_t/*XSPI_RegularCmdTypeDef*/     gCommand;

uint8_t JedecInfo[4];
uint8_t SFDP[256];
//uint8_t DataBuffer[4096];

extern SerialTransaction_t ST;

M2SerMem_t M2SM = {
  .local_ospi = &hxspi1,
  .pCommand = &gCommand,
  .Config = {},
  .pDataSegment = DataSegment,
  .pST = &ST,
  .MemoryConfigurationMode = 0,
  .MemoryBusMode = {_S1, _S1, _NONE, _S1}, // Write 1bit STR, Write 4 bit STR, Read 1 bit STR (slow)
  .DQS_Enabled = 0,
  .RegisterDummyCycles = 0,
  
// here we add information about the memory, which we optionally downloaded from serial I2C EEPROM on board for plug and play purpose  
  .pInfo = &SerialMemGlobalInfo, // 05 26
};

M2SerMem_t * pM2SM = &M2SM;

void MX_NOR_SetMode(M2SerMem_t * pM2SM, uint8_t newmode);
void MX_NOR_SetMode(M2SerMem_t * pM2SM, uint8_t newmode) {
  
  SerialConfiguration_t * MemoryBusMode = pM2SM->MemoryBusMode;
  
  pM2SM->DQS_Enabled = 0;
  
  switch(newmode) {
    
  case 0: // 1 bit SDR 6MHz max, read and write
    MemoryBusMode[0] = MemoryBusMode[1] = MemoryBusMode [3] = _S1;
    MemoryBusMode[2] = _NONE;
    pM2SM->MemoryConfigurationMode = 0;
    
    break;
  case 1: // 4 bit SDR SDR 50 MHz max, write only
    MemoryBusMode[0] = _S1;
    MemoryBusMode[1] = MemoryBusMode [3] = _S4;
    MemoryBusMode[2] = _NONE;
    pM2SM->MemoryConfigurationMode = 1;
    
    HAL_XSPI_SetPrescaler(&hxspi1, 2); // 144 / (3+1) = 36 MHz, 144 / (2+1) = 48 MHz. Display max speed spec is 16ns = 62.5 MHz
    break;
  default:
    while(1);
  }
  
}


// Needed function by memory
//==============================================================================
// Here we implement the generic functions that we need to operate properly the serial memory, not all the features...

//void SM_PresetCommandParameters(XSPI_RegularCmdTypeDef* pCommand, uint32_t TT, uint16_t CMD, void* pMem, uint32_t Addr, uint32_t DataSizeByte, int8_t DummyCycles);
//void ConfigInit(XSPI_AutoPollingTypeDef* pConfig, uint8_t preset);

//=== First, we try to read information from the memory

uint8_t MX_NOR_ReadStatusRegister(M2SerMem_t * pM2SM) {

  return 0;
}

void MX_NOR_WriteEnable(M2SerMem_t * pM2SM) {
}

void MX_NOR_WriteDisable(M2SerMem_t * pM2SM) {
}

void MX_NOR_WaitBusyEnds(M2SerMem_t * pM2SM) {
}


//========================================================
void MX_NOR_ReadCR(M2SerMem_t * pM2SM);
void MX_NOR_ReadCR(M2SerMem_t * pM2SM) {
}

void MX_NOR_WriteCR(M2SerMem_t * pM2SM, uint8_t Byte) {
}

void MX_NOR_ReadAllCR2(M2SerMem_t * pM2SM);
void MX_NOR_ReadAllCR2(M2SerMem_t * pM2SM) {
}

void MX_NOR_ReadCR2(M2SerMem_t * pM2SM, uint8_t index) {
}


void MX_NOR_WriteCR2(M2SerMem_t * pM2SM, uint8_t index, uint8_t byteval);
void MX_NOR_WriteCR2(M2SerMem_t * pM2SM, uint8_t index, uint8_t byteval) {
}

void MX_NOR_ReadSecurityRegister(M2SerMem_t * pM2SM);
void MX_NOR_ReadSecurityRegister(M2SerMem_t * pM2SM) {
}

void MX_NOR_ReadAllRegisters(M2SerMem_t * pM2SM) {
}

void MX_NOR_ReadJedec(M2SerMem_t * pM2SM, uint8_t* Bytes) {
}

void MX_NOR_ReadSFDP(M2SerMem_t * pM2SM, uint8_t* Bytes) {
}

void MX_NOR_ReadData(M2SerMem_t * pM2SM, uint32_t Addr, uint8_t* pBytes, uint32_t ByteSize) {
}

//////////////////////
void MX_NOR_EraseSegment(M2SerMem_t * pM2SM, uint32_t Addr) {
}

void MX_NOR_ProgramData(M2SerMem_t * pM2SM, uint32_t Addr, uint32_t SizeByte) {
}

//================ DISPLAY SPECIFIC COMMANDS TO IMPLEMENT

void QD_CMD(M2SerMem_t * pM2SM, uint8_t cmd);
void QD_CMD(M2SerMem_t * pM2SM, uint8_t cmd) {

  const SerialTransaction_t STs[3] = {
    // CMD; Addr; AddrSizeByte; DataSizeByte; DummyCycles;
    { 0x02, 0x00000000, 3, 0, 0 }, // 1bit STR (6 MHZ read and write)
    { 0x38, 0x00000000, 3, 0, 0 }, // 4bit STR (48 MHz write only)
  };
  int8_t mode = pM2SM->MemoryConfigurationMode;
  if(mode>=countof(STs)) while(1);
  SerialTransaction_t ST = STs[mode];
  ST.Addr = cmd<<8;

  SM_PresetCommandParameters(pM2SM, &ST); // WREN
  SM_DoTransactionCMD(pM2SM);
}

void QD_WR(M2SerMem_t * pM2SM, uint8_t cmd, uint8_t* pBytes, uint16_t NbBytes);
void QD_WR(M2SerMem_t * pM2SM, uint8_t cmd, uint8_t* pBytes, uint16_t NbBytes)
{
  const SerialTransaction_t STs[3] = {
    // CMD; Addr; AddrSizeByte; DataSizeByte; DummyCycles;
    { 0x02, 0x00000000, 3, 0, 0 }, // 1bit STR
    { 0x38, 0x00000000, 3, 0, 0 }, // 4bit STR (48 MHz write only)
  };
  int8_t mode = pM2SM->MemoryConfigurationMode;
  if(mode>=countof(STs)) while(1);
  SerialTransaction_t ST = STs[mode];
  ST.Addr = cmd<<8;
  ST.DataSizeByte = NbBytes;

  SM_PresetCommandParameters(pM2SM, &ST);
  SM_DoTransactionWrite(pM2SM, pBytes); // we base from beginning of buffer ?
}

void QD_RD(M2SerMem_t * pM2SM, uint8_t cmd, uint8_t* pBytes, uint16_t NbBytes);
void QD_RD(M2SerMem_t * pM2SM, uint8_t cmd, uint8_t* pBytes, uint16_t NbBytes)
{
  const SerialTransaction_t STs[3] = {
    // CMD; Addr; AddrSizeByte; DataSizeByte; DummyCycles;
    { 0x0B, 0x00000000, 3, 0, 8 }, // 1bit STR (write)
  };
  int8_t mode = pM2SM->MemoryConfigurationMode;
  if(mode>=countof(STs)) while(1); // no read allowed in 4 bit mode !
  SerialTransaction_t ST = STs[mode];
  ST.Addr = cmd<<8;
  ST.DataSizeByte = NbBytes;

  SM_PresetCommandParameters(pM2SM, &ST);
  SM_DoTransactionRead(pM2SM, pBytes);
}


uint8_t QD_ID[3];
uint8_t QD_Status[4];
uint8_t QD_PowerMode;
uint8_t QD_MADCTL;
uint8_t QD_COLMOD;
uint8_t QD_DIM;
uint8_t QD_DSM;
uint8_t QD_BST;
uint16_t QD_TFA;
uint16_t QD_VSA;
uint16_t QD_BFA;
uint16_t QD_VSP;
uint8_t QD_COLMOD;

uint16_t QD_LFA;
uint16_t QD_HSA;
uint16_t QD_RFA;

uint16_t QD_TFA;
uint16_t QD_VSA;
uint16_t QD_BFA;

// QSPI Display Specific
void QD_NOP(M2SerMem_t * pM2SM); // Do nothing command
void QD_NOP(M2SerMem_t * pM2SM) // Do nothing command
{
  QD_CMD(pM2SM, 0x00); // NOP
}

void QD_SW_RESET(M2SerMem_t * pM2SM); // SW RESET
void QD_SW_RESET(M2SerMem_t * pM2SM) // SW RESET
{
  QD_CMD(pM2SM, 0x01); // SW RESET
  HAL_Delay(5);
}

void QD_RD_DID(M2SerMem_t * pM2SM); // Read Display ID (3 bytes)
void QD_RD_DID(M2SerMem_t * pM2SM) // Read Display ID (3 bytes)
{
  QD_RD(pM2SM, 0x04, QD_ID, sizeof(QD_ID)); // Expected 0x77 0x09 0x16
}

void QD_RD_DST(M2SerMem_t * pM2SM); // Read Display Status (4 bytes)
void QD_RD_DST(M2SerMem_t * pM2SM) // Read Display Status (4 bytes)
{
  QD_RD(pM2SM, 0x09, QD_Status, sizeof(QD_Status));
}

void QD_RD_DPM(M2SerMem_t * pM2SM); // Read Display Power Mode (1 byte)
void QD_RD_DPM(M2SerMem_t * pM2SM) // Read Display Power Mode (1 byte)
{
  QD_RD(pM2SM, 0x0A, &QD_PowerMode, sizeof(QD_PowerMode));
}

void QD_RD_MADCTL(M2SerMem_t * pM2SM); // Read Display MADCTL (1 byte)
void QD_RD_MADCTL(M2SerMem_t * pM2SM) // Read Display MADCTL (1 byte)
{
  QD_RD(pM2SM, 0x0B, &QD_MADCTL, sizeof(QD_MADCTL));
}

void QD_RD_COLMOD(M2SerMem_t * pM2SM); // Read Display Read Pixel Format (1 byte)
void QD_RD_COLMOD(M2SerMem_t * pM2SM) // Read Display Read Pixel Format (1 byte)
{
  QD_RD(pM2SM, 0x0C, &QD_COLMOD, sizeof(QD_COLMOD));
}

void QD_RD_DIM(M2SerMem_t * pM2SM); // Read Display Image mode (1 byte)
void QD_RD_DIM(M2SerMem_t * pM2SM) // Read Display Image mode (1 byte)
{
  QD_RD(pM2SM, 0x0D, &QD_DIM, sizeof(QD_DIM));
}

void QD_RD_DSM(M2SerMem_t * pM2SM); // Read Display Signal Mode (1 byte)
void QD_RD_DSM(M2SerMem_t * pM2SM) // Read Display Signal Mode (1 byte)
{
  QD_RD(pM2SM, 0x0E, &QD_DSM, sizeof(QD_DSM));
}

void QD_RD_BST(M2SerMem_t * pM2SM); // Read Display Busy Status (1 byte)
void QD_RD_BST(M2SerMem_t * pM2SM) // Read Display Busy Status (1 byte)
{
  QD_RD(pM2SM, 0x0F, &QD_BST, sizeof(QD_BST));
}

void QD_SLPIN(M2SerMem_t * pM2SM); // Sleep in
void QD_SLPIN(M2SerMem_t * pM2SM) // Sleep in
{
  QD_CMD(pM2SM, 0x10);
}

void QD_SLPOUT(M2SerMem_t * pM2SM); // Sleep out
void QD_SLPOUT(M2SerMem_t * pM2SM) // Sleep out
{
  QD_CMD(pM2SM, 0x11);
  HAL_Delay(5);
}

void QD_NOR_OFF(M2SerMem_t * pM2SM); // Normal off
void QD_NOR_OFF(M2SerMem_t * pM2SM) // Normal off
{
  QD_CMD(pM2SM, 0x12);
}

void QD_NOR_ON(M2SerMem_t * pM2SM); // Normal on
void QD_NOR_ON(M2SerMem_t * pM2SM) // Normal on
{
  QD_CMD(pM2SM, 0x13);
}

void QD_INV_OFF(M2SerMem_t * pM2SM); // Display inversion off
void QD_INV_OFF(M2SerMem_t * pM2SM) // Display inversion off
{
  QD_CMD(pM2SM, 0x20);
}

void QD_INV_ON(M2SerMem_t * pM2SM); // Display inversion on
void QD_INV_ON(M2SerMem_t * pM2SM) // Display inversion on
{
  QD_CMD(pM2SM, 0x21);
}

void QD_DISP_OFF(M2SerMem_t * pM2SM); // Display off
void QD_DISP_OFF(M2SerMem_t * pM2SM) // Display off
{
  QD_CMD(pM2SM, 0x28);
}

void QD_DISP_ON(M2SerMem_t * pM2SM); // Display on
void QD_DISP_ON(M2SerMem_t * pM2SM) // Display on
{
  QD_CMD(pM2SM, 0x29);
}

void QD_CA_SET(M2SerMem_t * pM2SM, uint16_t XS, uint16_t XE); // column address set
void QD_CA_SET(M2SerMem_t * pM2SM, uint16_t XS, uint16_t XE) // column address set
{  
  uint8_t Data[4];
  
  Data[0] = (XS>>8);
  Data[1] = (XS & 0xFF);
  Data[2] = (XE>>8);
  Data[3] = (XE & 0xFF);
  
  QD_WR(pM2SM, 0x2A, Data, sizeof(Data));
}
    
void QD_RA_SET(M2SerMem_t * pM2SM, uint16_t YS, uint16_t YE); // row address set
void QD_RA_SET(M2SerMem_t * pM2SM, uint16_t YS, uint16_t YE) // row address set
{  
  uint8_t Data[4];

  Data[0] = (YS>>8);
  Data[1] = (YS & 0xFF);
  Data[2] = (YE>>8);
  Data[3] = (YE & 0xFF);
  
  QD_WR(pM2SM, 0x2B, Data, sizeof(Data));
}

void QD_RAM_WR(M2SerMem_t * pM2SM, uint8_t* pu8, uint32_t NbBytes); // Memory Write
void QD_RAM_WR(M2SerMem_t * pM2SM, uint8_t* pu8, uint32_t NbBytes) // Memory Write
{  
  QD_WR(pM2SM, 0x2C, pu8, NbBytes);
}

void QD_RAM_RD(M2SerMem_t * pM2SM, uint8_t* pu8, uint32_t NbBytes); // Memory read
void QD_RAM_RD(M2SerMem_t * pM2SM, uint8_t* pu8, uint32_t NbBytes) // Memory read
{
  QD_RD(pM2SM, 0x2E, pu8, NbBytes);
}

void QD_VSCR_DEF(M2SerMem_t * pM2SM, uint16_t QD_TFA, uint16_t QD_VSA, uint16_t QD_BFA); // Vertical Scrolling definition
void QD_VSCR_DEF(M2SerMem_t * pM2SM, uint16_t QD_TFA, uint16_t QD_VSA, uint16_t QD_BFA) // Vertical Scrolling definition
{
  uint8_t Data[6];
  Data[0] = (QD_TFA >> 8) & 1;
  Data[1] = QD_TFA & 0xFF;
  Data[2] = (QD_VSA >> 8) & 1;
  Data[3] = QD_VSA & 0xFF;
  Data[4] = (QD_BFA >> 8) & 1;
  Data[5] = QD_BFA & 0xFF;
  
  QD_WR(pM2SM, 0x2C, Data, sizeof(Data));
}

void QD_TE_OFF(M2SerMem_t * pM2SM); // Tearing Effect Signal OFF
void QD_TE_OFF(M2SerMem_t * pM2SM) // Tearing Effect Signal OFF
{
  QD_CMD(pM2SM, 0x34);
}

void QD_TE_ON(M2SerMem_t * pM2SM); // Tearing Effect Signal ON
void QD_TE_ON(M2SerMem_t * pM2SM) // Tearing Effect Signal ON
{
  QD_CMD(pM2SM, 0x35);
}

void QD_MAD_CTRL(M2SerMem_t * pM2SM, uint8_t QD_Madctrl); // Memory data access control
void QD_MAD_CTRL(M2SerMem_t * pM2SM, uint8_t QD_Madctrl)
{
  QD_WR(pM2SM, 0x36, &QD_Madctrl, sizeof(QD_Madctrl));
}


void QD_VSCRS_ADD(M2SerMem_t * pM2SM, uint16_t QD_VSP); // Vertical scolling address
void QD_VSCRS_ADD(M2SerMem_t * pM2SM, uint16_t QD_VSP)
{
  uint8_t Data[2];
  Data[0] = (QD_VSP >> 8) & 1;
  Data[1] = QD_VSP & 0xFF;
  QD_WR(pM2SM, 0x36, Data, sizeof(Data));
}

void QD_IDM_OFF(M2SerMem_t * pM2SM); // Idle mode OFF
void QD_IDM_OFF(M2SerMem_t * pM2SM) // Idle mode OFF
{
  QD_CMD(pM2SM, 0x38);
}

void QD_IDM_ON(M2SerMem_t * pM2SM); // Idle mode ON
void QD_IDM_ON(M2SerMem_t * pM2SM) // Idle mode ON
{
  QD_CMD(pM2SM, 0x39);
}

void QD_COL_MOD(M2SerMem_t * pM2SM, uint8_t QD_COLMOD); // Interface pixel format
void QD_COL_MOD(M2SerMem_t * pM2SM, uint8_t QD_COLMOD)
{
  QD_WR(pM2SM, 0x3A, &QD_COLMOD, sizeof(QD_COLMOD));
}

void QD_RAM_WRC(M2SerMem_t * pM2SM, uint8_t * pu8, uint32_t NbBytes); // memory write continue
void QD_RAM_WRC(M2SerMem_t * pM2SM, uint8_t * pu8, uint32_t NbBytes)
{
  QD_WR(pM2SM, 0x3C, pu8, NbBytes);
}
void QD_RAM_RDC(M2SerMem_t * pM2SM, uint8_t * pu8, uint32_t NbBytes); // memory read continue
void QD_RAM_RDC(M2SerMem_t * pM2SM, uint8_t * pu8, uint32_t NbBytes)
{
  QD_RD(pM2SM, 0x3D, pu8, NbBytes);
}

void QD_HSCR_DEF(M2SerMem_t * pM2SM, uint16_t QD_LFA, uint16_t QD_HSA, uint16_t QD_RFA); // Horizontal Scrolling Definition
void QD_HSCR_DEF(M2SerMem_t * pM2SM, uint16_t QD_LFA, uint16_t QD_HSA, uint16_t QD_RFA)
{
  uint8_t Data[6];
  Data[0] = (QD_LFA >> 8) & 1;
  Data[1] = QD_LFA & 0xFF;
  Data[2] = (QD_HSA >> 8) & 1;
  Data[3] = QD_HSA & 0xFF;
  Data[4] = (QD_RFA >> 8) & 1;
  Data[5] = QD_RFA & 0xFF;
  
  QD_WR(pM2SM, 0x2C, Data, sizeof(Data));
}

void QD_TESL_WR(M2SerMem_t * pM2SM, uint16_t QD_TE_LINE); // Write Tear scan line
void QD_TESL_WR(M2SerMem_t * pM2SM, uint16_t QD_TE_LINE)
{
  uint8_t Data[6];
  Data[0] = (QD_TE_LINE >> 8) & 0x0F;
  Data[1] = QD_TE_LINE & 0xFF;
  
  QD_WR(pM2SM, 0x44, Data, sizeof(Data));
}


uint16_t QD_TESL_RD(M2SerMem_t * pM2SM); // Read Tear scan line
uint16_t QD_TESL_RD(M2SerMem_t * pM2SM)
{
  uint8_t Data[2];
  uint16_t result;
  QD_RD(pM2SM, 0x45, Data, sizeof(Data));
  result = (Data[0]<<8) | Data[1];
  return result;
}

void QD_HSCRS_ADD(M2SerMem_t * pM2SM, uint16_t QD_HSP); // horizontal scrolling start address
void QD_HSCRS_ADD(M2SerMem_t * pM2SM, uint16_t QD_HSP)
{
  uint8_t Data[6];
  Data[0] = (QD_HSP >> 8) & 0x01;
  Data[1] = QD_HSP & 0xFF;
  
  QD_WR(pM2SM, 0x47, Data, sizeof(Data));
}
  
void QD_CP_ON(M2SerMem_t * pM2SM); // compress ON
void QD_CP_ON(M2SerMem_t * pM2SM) // compress ON
{
  QD_CMD(pM2SM, 0x4A);
}

void QD_CP_OFF(M2SerMem_t * pM2SM); // compress OFF
void QD_CP_OFF(M2SerMem_t * pM2SM) // compress OFF
{
  QD_CMD(pM2SM, 0x4B);
}

void QD_RAM_CLACCT(M2SerMem_t * pM2SM); // memory clear act
void QD_RAM_CLACCT(M2SerMem_t * pM2SM)
{
  QD_CMD(pM2SM, 0x4C);
}

void QD_RAM_CLSESR(M2SerMem_t * pM2SM); // memory clear set R
void QD_RAM_CLSESR(M2SerMem_t * pM2SM)
{
  QD_CMD(pM2SM, 0x4D);
}

void QD_RAM_CLSETG(M2SerMem_t * pM2SM); // memory clear set G
void QD_RAM_CLSETG(M2SerMem_t * pM2SM)
{
  QD_CMD(pM2SM, 0x4E);
}

void QD_RAM_CLSETB(M2SerMem_t * pM2SM); // memory clear set B
void QD_RAM_CLSETB(M2SerMem_t * pM2SM)
{
  QD_CMD(pM2SM, 0x4F);
}

void QD_CDC_CTR(M2SerMem_t * pM2SM, uint8_t CDC); // CDC control
void QD_CDC_CTR(M2SerMem_t * pM2SM, uint8_t CDC)
{
  QD_WR(pM2SM, 0x50, &CDC, sizeof(CDC));
}

void QD_WR_DISBV(M2SerMem_t * pM2SM, uint8_t BRI); // Write Display Brightness
void QD_WR_DISBV(M2SerMem_t * pM2SM, uint8_t BRI)
{
  QD_WR(pM2SM, 0x51, &BRI, sizeof(BRI));
}


uint8_t QD_RD_DISBV(M2SerMem_t * pM2SM); // Read Display Brightness
uint8_t QD_RD_DISBV(M2SerMem_t * pM2SM) 
{
  uint8_t result;
  QD_RD(pM2SM, 0x52, &result, sizeof(result));
  return result;
}

void QD_WR_CTRLD(M2SerMem_t * pM2SM, uint8_t REG); // Write CTRL display
void QD_WR_CTRLD(M2SerMem_t * pM2SM, uint8_t REG)
{
  QD_WR(pM2SM, 0x53, &REG, sizeof(REG));
}

uint8_t QD_RD_CTRLD(M2SerMem_t * pM2SM); // Read CTRL Display 
uint8_t QD_RD_CTRLD(M2SerMem_t * pM2SM)
{
  uint8_t result;
  QD_RD(pM2SM, 0x54, &result, sizeof(result));
  return result;
}

uint8_t QD_RD_ID1(M2SerMem_t * pM2SM); // Read Display 
uint8_t QD_RD_ID1(M2SerMem_t * pM2SM) // Read Display 
{
  uint8_t result;
  QD_RD(pM2SM, 0x54, &result, sizeof(result));
  return result;
}

uint8_t QD_RD_ID2(M2SerMem_t * pM2SM); // Read Display 
uint8_t QD_RD_ID2(M2SerMem_t * pM2SM) // Read Display 
{
  uint8_t result;
  QD_RD(pM2SM, 0x54, &result, sizeof(result));
  return result;
}

uint8_t QD_RD_ID3(M2SerMem_t * pM2SM); // Read Display 
uint8_t QD_RD_ID3(M2SerMem_t * pM2SM) // Read Display 
{
  uint8_t result;
  QD_RD(pM2SM, 0x54, &result, sizeof(result));
  return result;
}



//================================= 8>< ------------------------------------------------------------------------
typedef struct
{ // in increasing bit position 0.... 31
    uint8_t R;
    uint8_t G;
    uint8_t B;
}RGB_Pixel_t; // less than 32 bits

RGB_Pixel_t Frame64[64][360];

//========================================================
// Test the driver
extern hal_xspi_handle_t/*XSPI_HandleTypeDef*/ hxspi1; // new add HAL2
uint8_t Impedance = 6;
volatile uint8_t test_branch = 1;
uint8_t Mem_page[32];

void MX25LM5145G_Test(void);
void 
MX25LM5145G_Test(void)
{
  //HAL_XSPI_Init(&hxspi1, HAL_XSPI1); // new added HAL2
  SerialMem_init();
  
  // prepare autopoll
  SM_ConfigInit(pM2SM);
   
  SerialMemoryTuneDelay();
  
  
void panel_st77916_init(M2SerMem_t * pM2SM);
  panel_st77916_init(pM2SM);
//  while(1);
  
  DataBufferFill(0,1024,0,1);
  QD_RAM_WR(pM2SM, DataSegment, 1024 );
  DataBufferFill(0,1024,0,0);
  QD_RAM_RD(pM2SM, DataSegment, 1024 );
  
  QD_DISP_ON(pM2SM);

  
  //QD_RD_DID(pM2SM);
int QD_DemoScreen(char* text);    

  MX_NOR_SetMode(pM2SM, 1); // activate 4 bit write mode
  
  QD_DemoScreen("Hello world guys!");  
  QD_RAM_WR(pM2SM,  (uint8_t*)Frame64, 360*3*48); // V=0..63 (if block transfer > 64 kbyte, does not work)
  
  QD_DemoScreen("This is Seb's code");                
  QD_RAM_WRC(pM2SM, (uint8_t*)Frame64, 360*3*48); // V=64..127 
                
  QD_DemoScreen("QSPI Display 360x360");
  QD_RAM_WRC(pM2SM, (uint8_t*)Frame64, 360*3*48); // V=128..195 
                
  QD_DemoScreen("NUCLEO-C5 1M");                
  QD_RAM_WRC(pM2SM, (uint8_t*)Frame64, 360*3*48); // V=196..255 
                
  QD_DemoScreen("4 bit mode @48 MHz");                
  QD_RAM_WRC(pM2SM, (uint8_t*)Frame64, 360*3*48); // V=256..319
                
  QD_DemoScreen("Writing by 48 lines slices");                
  QD_RAM_WRC(pM2SM, (uint8_t*)Frame64, 360*3*40); // V=320..359 
                
  QD_DemoScreen("Happy 2026!");                
  QD_RAM_WRC(pM2SM, (uint8_t*)Frame64, 360*3*48); // V=256..319
                
  QD_DemoScreen("***********");                
  QD_RAM_WRC(pM2SM, (uint8_t*)Frame64, 360*3*40); // V=320..359 

//  QD_RD_DID(pM2SM);
//  QD_RAM_CLACCT(pM2SM);
  //QD_SLPOUT(pM2SM);  
  
  while(0)
    NOPs(1);
}


// === GPT generated test picture

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define LCD_WIDTH   360
#define LCD_HEIGHT  48
#define FRAMEBUFFER_SIZE   (LCD_WIDTH * LCD_HEIGHT / 8)





const RGB_Pixel_t Pix_Black = { 0,0,0 };
const RGB_Pixel_t Pix_Write = { 0x3F<<2, 0x3F<<2, 0x3F<<2 };
RGB_Pixel_t Pixel;

/* 5x7 font subset */
typedef struct {
    char ch;
    uint8_t data[5];
} Font5x7Char;

// ALFRED VERSION FOR ASCII TABLE

// 5x7 font table for ASCII characters 0x20 (space) to 0x5A ('Z')
// Each byte represents a row, bits 0-4 used for pixels (LSB = leftmost pixel)
/* 5x7 font for ASCII 32 to 127 */

static const Font5x7Char font5x7_table[] = {
    { ' ', { 0x00,0x00,0x00,0x00,0x00 } }, // 32 Space
    { '!', { 0x00,0x00,0x5F,0x00,0x00 } },
    { '"', { 0x00,0x07,0x00,0x07,0x00 } },
    { '#', { 0x14,0x7F,0x14,0x7F,0x14 } },
    { '$', { 0x24,0x2A,0x7F,0x2A,0x12 } },
    { '%', { 0x23,0x13,0x08,0x64,0x62 } },
    { '&', { 0x36,0x49,0x55,0x22,0x50 } },
    { '\'',{ 0x00,0x05,0x03,0x00,0x00 } },
    { '(', { 0x00,0x1C,0x22,0x41,0x00 } },
    { ')', { 0x00,0x41,0x22,0x1C,0x00 } },
    { '*', { 0x14,0x08,0x3E,0x08,0x14 } },
    { '+', { 0x08,0x08,0x3E,0x08,0x08 } },
    { ',', { 0x00,0x50,0x30,0x00,0x00 } },
    { '-', { 0x08,0x08,0x08,0x08,0x08 } },
    { '.', { 0x00,0x60,0x60,0x00,0x00 } },
    { '/', { 0x20,0x10,0x08,0x04,0x02 } },
    { '0', { 0x3E,0x51,0x49,0x45,0x3E } },
    { '1', { 0x00,0x42,0x7F,0x40,0x00 } },
    { '2', { 0x42,0x61,0x51,0x49,0x46 } },
    { '3', { 0x21,0x41,0x45,0x4B,0x31 } },
    { '4', { 0x18,0x14,0x12,0x7F,0x10 } },
    { '5', { 0x27,0x45,0x45,0x45,0x39 } },
    { '6', { 0x3C,0x4A,0x49,0x49,0x30 } },
    { '7', { 0x01,0x71,0x09,0x05,0x03 } },
    { '8', { 0x36,0x49,0x49,0x49,0x36 } },
    { '9', { 0x06,0x49,0x49,0x29,0x1E } },
    { ':', { 0x00,0x36,0x36,0x00,0x00 } },
    { ';', { 0x00,0x56,0x36,0x00,0x00 } },
    { '<', { 0x08,0x14,0x22,0x41,0x00 } },
    { '=', { 0x14,0x14,0x14,0x14,0x14 } },
    { '>', { 0x00,0x41,0x22,0x14,0x08 } },
    { '?', { 0x02,0x01,0x51,0x09,0x06 } },
    { '@', { 0x32,0x49,0x79,0x41,0x3E } },
    { 'A', { 0x7E,0x11,0x11,0x11,0x7E } },
    { 'B', { 0x7F,0x49,0x49,0x49,0x36 } },
    { 'C', { 0x3E,0x41,0x41,0x41,0x22 } },
    { 'D', { 0x7F,0x41,0x41,0x22,0x1C } },
    { 'E', { 0x7F,0x49,0x49,0x49,0x41 } },
    { 'F', { 0x7F,0x09,0x09,0x09,0x01 } },
    { 'G', { 0x3E,0x41,0x49,0x49,0x7A } },
    { 'H', { 0x7F,0x08,0x08,0x08,0x7F } },
    { 'I', { 0x00,0x41,0x7F,0x41,0x00 } },
    { 'J', { 0x20,0x40,0x41,0x3F,0x01 } },
    { 'K', { 0x7F,0x08,0x14,0x22,0x41 } },
    { 'L', { 0x7F,0x40,0x40,0x40,0x40 } },
    { 'M', { 0x7F,0x02,0x0C,0x02,0x7F } },
    { 'N', { 0x7F,0x04,0x08,0x10,0x7F } },
    { 'O', { 0x3E,0x41,0x41,0x41,0x3E } },
    { 'P', { 0x7F,0x09,0x09,0x09,0x06 } },
    { 'Q', { 0x3E,0x41,0x51,0x21,0x5E } },
    { 'R', { 0x7F,0x09,0x19,0x29,0x46 } },
    { 'S', { 0x46,0x49,0x49,0x49,0x31 } },
    { 'T', { 0x01,0x01,0x7F,0x01,0x01 } },
    { 'U', { 0x3F,0x40,0x40,0x40,0x3F } },
    { 'V', { 0x1F,0x20,0x40,0x20,0x1F } },
    { 'W', { 0x3F,0x40,0x38,0x40,0x3F } },
    { 'X', { 0x63,0x14,0x08,0x14,0x63 } },
    { 'Y', { 0x07,0x08,0x70,0x08,0x07 } },
    { 'Z', { 0x61,0x51,0x49,0x45,0x43 } },
    { '[', { 0x00,0x7F,0x41,0x41,0x00 } },
    { '\\',{ 0x02,0x04,0x08,0x10,0x20 } },
    { ']', { 0x00,0x41,0x41,0x7F,0x00 } },
    { '^', { 0x04,0x02,0x01,0x02,0x04 } },
    { '_', { 0x40,0x40,0x40,0x40,0x40 } },
    { '`', { 0x00,0x01,0x02,0x04,0x00 } },
    { 'a', { 0x20,0x54,0x54,0x54,0x78 } },
    { 'b', { 0x7F,0x48,0x44,0x44,0x38 } },
    { 'c', { 0x38,0x44,0x44,0x44,0x20 } },
    { 'd', { 0x38,0x44,0x44,0x48,0x7F } },
    { 'e', { 0x38,0x54,0x54,0x54,0x18 } },
    { 'f', { 0x08,0x7E,0x09,0x01,0x02 } },
    { 'g', { 0x0C,0x52,0x52,0x52,0x3E } },
    { 'h', { 0x7F,0x08,0x04,0x04,0x78 } },
    { 'i', { 0x00,0x44,0x7D,0x40,0x00 } },
    { 'j', { 0x20,0x40,0x44,0x3D,0x00 } },
    { 'k', { 0x7F,0x10,0x28,0x44,0x00 } },
    { 'l', { 0x00,0x41,0x7F,0x40,0x00 } },
    { 'm', { 0x7C,0x04,0x18,0x04,0x78 } },
    { 'n', { 0x7C,0x08,0x04,0x04,0x78 } },
    { 'o', { 0x38,0x44,0x44,0x44,0x38 } },
    { 'p', { 0x7C,0x14,0x14,0x14,0x08 } },
    { 'q', { 0x08,0x14,0x14,0x18,0x7C } },
    { 'r', { 0x7C,0x08,0x04,0x04,0x08 } },
    { 's', { 0x48,0x54,0x54,0x54,0x20 } },
    { 't', { 0x04,0x3F,0x44,0x40,0x20 } },
    { 'u', { 0x3C,0x40,0x40,0x20,0x7C } },
    { 'v', { 0x1C,0x20,0x40,0x20,0x1C } },
    { 'w', { 0x3C,0x40,0x30,0x40,0x3C } },
    { 'x', { 0x44,0x28,0x10,0x28,0x44 } },
    { 'y', { 0x0C,0x50,0x50,0x50,0x3C } },
    { 'z', { 0x44,0x64,0x54,0x4C,0x44 } },
    { '{', { 0x00,0x08,0x36,0x41,0x00 } },
    { '|', { 0x00,0x00,0x7F,0x00,0x00 } },
    { '}', { 0x00,0x41,0x36,0x08,0x00 } },
    { '~', { 0x08,0x04,0x08,0x10,0x08 } },
    { 127, { 0x00,0x00,0x00,0x00,0x00 } } // DEL (non-printable)
};

#define FONT_W 5
#define FONT_H 7
#define FONT_SPACING 1

static const Font5x7Char* find_glyph(char c);
static const Font5x7Char* find_glyph(char c)
{
    for (size_t i = 0; i < sizeof(font5x7_table)/sizeof(font5x7_table[0]); ++i) {
        if (font5x7_table[i].ch == c) return &font5x7_table[i];
    }
    // fallback: space
    for (size_t i = 0; i < sizeof(font5x7_table)/sizeof(font5x7_table[0]); ++i) {
        if (font5x7_table[i].ch == ' ') return &font5x7_table[i];
    }
    return NULL;
}

static void set_pixel(uint8_t *fb, int x, int y, int value);
static void set_pixel(uint8_t *fb, int x, int y, int value)
{
    if ((unsigned)x >= LCD_WIDTH || (unsigned)y >= LCD_HEIGHT) return;
//    int index = y * LCD_WIDTH + x;
//    int byte  = index >> 3;
//    int bit   = index & 7;
    if (value)
      CopyFromToByteSize ((void*)&Pix_Write, &Frame64[y][x], sizeof(Pix_Write));
        //fb[byte] |=  (1u << bit);
    else
        //fb[byte] &= ~(1u << bit);
      CopyFromToByteSize ((void*)&Pix_Black, &Frame64[y][x], sizeof(Pix_Write));
}

static int string_width(const char *s);
static int string_width(const char *s)
{
    int count = 0;
    while (*s) {
        if (*s != '\n') ++count;
        ++s;
    }
    if (count == 0) return 0;
    return count * FONT_W + (count - 1) * FONT_SPACING;
}

static void draw_char(uint8_t *fb, int x, int y, char c);
static void draw_char(uint8_t *fb, int x, int y, char c)
{
    const Font5x7Char *g = find_glyph(c);
    if (!g) return;

    for (int col = 0; col < FONT_W; ++col) {
        uint8_t col_bits = g->data[col];
        for (int row = 0; row < FONT_H; ++row) {
            int on = (col_bits >> row) & 1;
            if (on) set_pixel(fb, x + col, y + row, 1);
        }
    }
}

static void draw_string(uint8_t *fb, int x, int y, const char *s);
static void draw_string(uint8_t *fb, int x, int y, const char *s)
{
    int cx = x;
    while (*s) {
        draw_char(fb, cx, y, *s);
        cx += FONT_W + FONT_SPACING;
        ++s;
    }
}

int QD_DemoScreen(char* text);
int QD_DemoScreen(char* text)
{
    FillByteToByteSize ( 0, (const void*) Frame64, sizeof(Frame64)); // clear the 360x48 pixel slice buffer RGB Buffer
    static uint8_t fb[FRAMEBUFFER_SIZE]; // B&W 1 bit per pixel buffer
    memset(fb, 0, sizeof(fb));

    //const char *text = "Hello World, C5 1M, XMAS 2025";

    int tw = string_width(text);
    int x = (LCD_WIDTH  - tw) / 2;
    int y = (LCD_HEIGHT - FONT_H) / 2;

    //draw_string(fb, x, y, text);
    draw_string( fb, x, y, text);

    return 0;
    // Dump as C array:
    //printf("const uint8_t framebuffer_hello[%d] = {\n", FRAMEBUFFER_SIZE);
/*    for (int i = 0; i < FRAMEBUFFER_SIZE; ++i) {
        if (i % 16 == 0) printf("    ");
        //printf("0x%02X,", fb[i]);
        if (i % 16 == 15) printf("\n");
    }
    printf("};\n");*/
    return 0;
}

//--- 
typedef struct {
    int cmd;                /*<! The specific LCD command */
    const void *data;       /*<! Buffer that holds the command specific data */
    size_t data_bytes;      /*<! Size of `data` in memory, in bytes */
    unsigned int delay_ms;  /*<! Delay in milliseconds after this command */
} panel_lcd_vendor_init_cmd_t;


/*
Example: After the reset command, wait at least 120ms before sending further commands.

Ensure the Sleep Out command (usually 0x11) is sent and followed by the required delay (typically >120ms).
Confirm the Display ON command (usually 0x29) is sent after sleep out.
Verify no conflicting commands are sent after turning the display on.

Next improvement is to manage NULL parameter which then uses the CMD instead of WR
Some command do not have extra data byte to write, assumed discarded by controller

*/
static const panel_lcd_vendor_init_cmd_t vendor_specific_init_default[] = {
{ 0xF0, (uint8_t []){ 0x28}, 1, 0},
{ 0xF2, (uint8_t []){ 0x28}, 1, 0},
{ 0x73, (uint8_t []){ 0xF0}, 1, 0},
{ 0x76, (uint8_t []){ 0x0F}, 1, 0},
{ 0x7C, (uint8_t []){ 0xD1}, 1, 0},
{ 0x83, (uint8_t []){ 0xE0}, 1, 0},
{ 0x84, (uint8_t []){ 0x61}, 1, 0},
{ 0xF2, (uint8_t []){ 0x82}, 1, 0},
{ 0xF0, (uint8_t []){ 0x00}, 1, 0},
{ 0xF0, (uint8_t []){ 0x01}, 1, 0},
{ 0xF1, (uint8_t []){ 0x01}, 1, 0},
{ 0xB0, (uint8_t []){ 0x52}, 1, 0},
{ 0xB1, (uint8_t []){ 0x49}, 1, 0},
{ 0xB2, (uint8_t []){ 0x24}, 1, 0},
{ 0xB3, (uint8_t []){ 0x01}, 1, 0},
{ 0xB4, (uint8_t []){ 0x66}, 1, 0},
{ 0xB5, (uint8_t []){ 0x44}, 1, 0},
{ 0xB6, (uint8_t []){ 0xC5}, 1, 0},
{ 0xB7, (uint8_t []){ 0x40}, 1, 0},
{ 0xB8, (uint8_t []){ 0x86}, 1, 0},
{ 0xB9, (uint8_t []){ 0x15}, 1, 0},
{ 0xBA, (uint8_t []){ 0x00}, 1, 0},
{ 0xBB, (uint8_t []){ 0x08}, 1, 0},
{ 0xBC, (uint8_t []){ 0x08}, 1, 0},
{ 0xBD, (uint8_t []){ 0x00}, 1, 0},
{ 0xBE, (uint8_t []){ 0x00}, 1, 0},
{ 0xBF, (uint8_t []){ 0x07}, 1, 0},
{ 0xC0, (uint8_t []){ 0x80}, 1, 0},
{ 0xC1, (uint8_t []){ 0x10}, 1, 0},
{ 0xC2, (uint8_t []){ 0x37}, 1, 0},
{ 0xC3, (uint8_t []){ 0x80}, 1, 0},
{ 0xC4, (uint8_t []){ 0x10}, 1, 0},
{ 0xC5, (uint8_t []){ 0x37}, 1, 0},
{ 0xC6, (uint8_t []){ 0xA9}, 1, 0},
{ 0xC7, (uint8_t []){ 0x41}, 1, 0},
{ 0xC8, (uint8_t []){ 0x01}, 1, 0},
{ 0xC9, (uint8_t []){ 0xA9}, 1, 0},
{ 0xCA, (uint8_t []){ 0x41}, 1, 0},
{ 0xCB, (uint8_t []){ 0x01}, 1, 0},
{ 0xCC, (uint8_t []){ 0x7F}, 1, 0},
{ 0xCD, (uint8_t []){ 0x7F}, 1, 0},
{ 0xCE, (uint8_t []){ 0xFF}, 1, 0},
{ 0xD0, (uint8_t []){ 0x91}, 1, 0},
{ 0xD1, (uint8_t []){ 0x68}, 1, 0},
{ 0xD2, (uint8_t []){ 0x68}, 1, 0},
{ 0xF5, (uint8_t []){ 0x00, 0xA5}, 2, 0},
{ 0xF1, (uint8_t []){ 0x10}, 1, 0},
{ 0xF0, (uint8_t []){ 0x00}, 1, 0},
{ 0xF0, (uint8_t []){ 0x02}, 1, 0},
{ 0xE0, (uint8_t []){ 0xF0, 0x0E, 0x14, 0x0B, 0x0B, 0x16, 0x3A, 0x44, 0x4E, 0x18, 0x14, 0x13, 0x2F, 0x35}, 14, 0},
{ 0xE1, (uint8_t []){ 0xF0, 0x0D, 0x13, 0x0B, 0x0A, 0x16, 0x39, 0x43, 0x4E, 0x17, 0x13, 0x13, 0x2E, 0x34}, 14, 0},
{ 0xF0, (uint8_t []){ 0x10}, 1, 0},
{ 0xF3, (uint8_t []){ 0x10}, 1, 0},
{ 0xE0, (uint8_t []){ 0x09}, 1, 0},
{ 0xE1, (uint8_t []){ 0x00}, 1, 0},
{ 0xE2, (uint8_t []){ 0x03}, 1, 0},
{ 0xE3, (uint8_t []){ 0x00}, 1, 0},
{ 0xE4, (uint8_t []){ 0xE0}, 1, 0},
{ 0xE5, (uint8_t []){ 0x06}, 1, 0},
{ 0xE6, (uint8_t []){ 0x21}, 1, 0},
{ 0xE7, (uint8_t []){ 0x00}, 1, 0},
{ 0xE8, (uint8_t []){ 0x05}, 1, 0},
{ 0xE9, (uint8_t []){ 0x82}, 1, 0},
{ 0xEA, (uint8_t []){ 0xDE}, 1, 0},
{ 0xEB, (uint8_t []){ 0xC0}, 1, 0},
{ 0xEC, (uint8_t []){ 0x40}, 1, 0},
{ 0xED, (uint8_t []){ 0x84}, 1, 0},
{ 0xEE, (uint8_t []){ 0xFF}, 1, 0},
{ 0xEF, (uint8_t []){ 0x71}, 1, 0},
{ 0xF8, (uint8_t []){ 0xFF}, 1, 0},
{ 0xF9, (uint8_t []){ 0x50}, 1, 0},
{ 0xFA, (uint8_t []){ 0xFF}, 1, 0},
{ 0xFB, (uint8_t []){ 0xF3}, 1, 0},
{ 0xFC, (uint8_t []){ 0x00}, 1, 0},
{ 0xFD, (uint8_t []){ 0x00}, 1, 0},
{ 0xFE, (uint8_t []){ 0x00}, 1, 0},
{ 0xFF, (uint8_t []){ 0x00}, 1, 0},
{ 0x60, (uint8_t []){ 0x42}, 1, 0},
{ 0x61, (uint8_t []){ 0xDF}, 1, 0},
{ 0x62, (uint8_t []){ 0x40}, 1, 0},
{ 0x63, (uint8_t []){ 0x40}, 1, 0},
{ 0x64, (uint8_t []){ 0x02}, 1, 0},
{ 0x65, (uint8_t []){ 0x00}, 1, 0},
{ 0x66, (uint8_t []){ 0x00}, 1, 0},
{ 0x67, (uint8_t []){ 0x00}, 1, 0},
{ 0x68, (uint8_t []){ 0x00}, 1, 0},
{ 0x69, (uint8_t []){ 0x00}, 1, 0},
{ 0x6A, (uint8_t []){ 0x00}, 1, 0},
{ 0x6B, (uint8_t []){ 0x00}, 1, 0},
{ 0x70, (uint8_t []){ 0x42}, 1, 0},
{ 0x71, (uint8_t []){ 0xDF}, 1, 0},
{ 0x72, (uint8_t []){ 0x40}, 1, 0},
{ 0x73, (uint8_t []){ 0x40}, 1, 0},
{ 0x74, (uint8_t []){ 0x01}, 1, 0},
{ 0x75, (uint8_t []){ 0x00}, 1, 0},
{ 0x76, (uint8_t []){ 0x00}, 1, 0},
{ 0x77, (uint8_t []){ 0x00}, 1, 0},
{ 0x78, (uint8_t []){ 0x00}, 1, 0},
{ 0x79, (uint8_t []){ 0x00}, 1, 0},
{ 0x7A, (uint8_t []){ 0x00}, 1, 0},
{ 0x7B, (uint8_t []){ 0x00}, 1, 0},
{ 0x80, (uint8_t []){ 0x48}, 1, 0},
{ 0x81, (uint8_t []){ 0x00}, 1, 0},
{ 0x82, (uint8_t []){ 0x04}, 1, 0},
{ 0x83, (uint8_t []){ 0x02}, 1, 0},
{ 0x84, (uint8_t []){ 0xDC}, 1, 0},
{ 0x85, (uint8_t []){ 0x00}, 1, 0},
{ 0x86, (uint8_t []){ 0x00}, 1, 0},
{ 0x87, (uint8_t []){ 0x00}, 1, 0},
{ 0x88, (uint8_t []){ 0x48}, 1, 0},
{ 0x89, (uint8_t []){ 0x00}, 1, 0},
{ 0x8A, (uint8_t []){ 0x06}, 1, 0},
{ 0x8B, (uint8_t []){ 0x02}, 1, 0},
{ 0x8C, (uint8_t []){ 0xDE}, 1, 0},
{ 0x8D, (uint8_t []){ 0x00}, 1, 0},
{ 0x8E, (uint8_t []){ 0x00}, 1, 0},
{ 0x8F, (uint8_t []){ 0x00}, 1, 0},
{ 0x90, (uint8_t []){ 0x48}, 1, 0},
{ 0x91, (uint8_t []){ 0x00}, 1, 0},
{ 0x92, (uint8_t []){ 0x08}, 1, 0},
{ 0x93, (uint8_t []){ 0x02}, 1, 0},
{ 0x94, (uint8_t []){ 0xE0}, 1, 0},
{ 0x95, (uint8_t []){ 0x00}, 1, 0},
{ 0x96, (uint8_t []){ 0x00}, 1, 0},
{ 0x97, (uint8_t []){ 0x00}, 1, 0},
{ 0x98, (uint8_t []){ 0x48}, 1, 0},
{ 0x99, (uint8_t []){ 0x00}, 1, 0},
{ 0x9A, (uint8_t []){ 0x0A}, 1, 0},
{ 0x9B, (uint8_t []){ 0x02}, 1, 0},
{ 0x9C, (uint8_t []){ 0xE2}, 1, 0},
{ 0x9D, (uint8_t []){ 0x00}, 1, 0},
{ 0x9E, (uint8_t []){ 0x00}, 1, 0},
{ 0x9F, (uint8_t []){ 0x00}, 1, 0},
{ 0xA0, (uint8_t []){ 0x48}, 1, 0},
{ 0xA1, (uint8_t []){ 0x00}, 1, 0},
{ 0xA2, (uint8_t []){ 0x03}, 1, 0},
{ 0xA3, (uint8_t []){ 0x02}, 1, 0},
{ 0xA4, (uint8_t []){ 0xDB}, 1, 0},
{ 0xA5, (uint8_t []){ 0x00}, 1, 0},
{ 0xA6, (uint8_t []){ 0x00}, 1, 0},
{ 0xA7, (uint8_t []){ 0x00}, 1, 0},
{ 0xA8, (uint8_t []){ 0x48}, 1, 0},
{ 0xA9, (uint8_t []){ 0x00}, 1, 0},
{ 0xAA, (uint8_t []){ 0x05}, 1, 0},
{ 0xAB, (uint8_t []){ 0x02}, 1, 0},
{ 0xAC, (uint8_t []){ 0xDD}, 1, 0},
{ 0xAD, (uint8_t []){ 0x00}, 1, 0},
{ 0xAE, (uint8_t []){ 0x00}, 1, 0},
{ 0xAF, (uint8_t []){ 0x00}, 1, 0},
{ 0xB0, (uint8_t []){ 0x48}, 1, 0},
{ 0xB1, (uint8_t []){ 0x00}, 1, 0},
{ 0xB2, (uint8_t []){ 0x07}, 1, 0},
{ 0xB3, (uint8_t []){ 0x02}, 1, 0},
{ 0xB4, (uint8_t []){ 0xDF}, 1, 0},
{ 0xB5, (uint8_t []){ 0x00}, 1, 0},
{ 0xB6, (uint8_t []){ 0x00}, 1, 0},
{ 0xB7, (uint8_t []){ 0x00}, 1, 0},
{ 0xB8, (uint8_t []){ 0x48}, 1, 0},
{ 0xB9, (uint8_t []){ 0x00}, 1, 0},
{ 0xBA, (uint8_t []){ 0x09}, 1, 0},
{ 0xBB, (uint8_t []){ 0x02}, 1, 0},
{ 0xBC, (uint8_t []){ 0xE1}, 1, 0},
{ 0xBD, (uint8_t []){ 0x00}, 1, 0},
{ 0xBE, (uint8_t []){ 0x00}, 1, 0},
{ 0xBF, (uint8_t []){ 0x00}, 1, 0},
{ 0xC0, (uint8_t []){ 0x65}, 1, 0},
{ 0xC1, (uint8_t []){ 0x74}, 1, 0},
{ 0xC2, (uint8_t []){ 0x47}, 1, 0},
{ 0xC3, (uint8_t []){ 0x56}, 1, 0},
{ 0xC4, (uint8_t []){ 0xAA}, 1, 0},
{ 0xC5, (uint8_t []){ 0x11}, 1, 0},
{ 0xC6, (uint8_t []){ 0x00}, 1, 0},
{ 0xC7, (uint8_t []){ 0x2A}, 1, 0},
{ 0xC8, (uint8_t []){ 0xA2}, 1, 0},
{ 0xC9, (uint8_t []){ 0x33}, 1, 0},
{ 0xD0, (uint8_t []){ 0x65}, 1, 0},
{ 0xD1, (uint8_t []){ 0x74}, 1, 0},
{ 0xD2, (uint8_t []){ 0x47}, 1, 0},
{ 0xD3, (uint8_t []){ 0x56}, 1, 0},
{ 0xD4, (uint8_t []){ 0xAA}, 1, 0},
{ 0xD5, (uint8_t []){ 0x11}, 1, 0},
{ 0xD6, (uint8_t []){ 0x00}, 1, 0},
{ 0xD7, (uint8_t []){ 0x2A}, 1, 0},
{ 0xD8, (uint8_t []){ 0xA2}, 1, 0},
{ 0xD9, (uint8_t []){ 0x33}, 1, 0},
{ 0xF3, (uint8_t []){ 0x01}, 1, 0},
{ 0xF0, (uint8_t []){ 0x00}, 1, 0},
{ 0x21, (uint8_t []){ 0x00}, 1, 0}, // no parameter
{ 0x11, (uint8_t []){ 0x00}, 1, 120}, // no parameter
{ 0x29, (uint8_t []){ 0x00}, 1, 0}, // no parameter
};

void panel_st77916_init(M2SerMem_t * pM2SM);
void panel_st77916_init(M2SerMem_t * pM2SM)
{
  
    const panel_lcd_vendor_init_cmd_t *init_cmds = NULL;
    uint16_t init_cmds_size = 0;  
  /*
    RETURN_ON_ERROR(tx_param(st77916, io, LCD_CMD_MADCTL, (uint8_t[]) {
        st77916->madctl_val,
    }, 1), TAG, "send command failed");
    RETURN_ON_ERROR(tx_param(st77916, io, LCD_CMD_COLMOD, (uint8_t[]) {
        st77916->colmod_val,
    }, 1), TAG, "send command failed");
*/
    // vendor specific initialization, it can be different between manufacturers
    // should consult the LCD supplier for initialization sequence code
/*    if (st77916->init_cmds) {
        init_cmds = st77916->init_cmds;
        init_cmds_size = st77916->init_cmds_size;
    } else {*/
        init_cmds = vendor_specific_init_default;
        init_cmds_size = sizeof(vendor_specific_init_default) / sizeof(panel_lcd_vendor_init_cmd_t);
/*    }*/

    for (int i = 0; i < init_cmds_size; i++) {
        // Check if the command has been used or conflicts with the internal
/*        if (is_user_set && (init_cmds[i].data_bytes > 0)) {
            switch (init_cmds[i].cmd) {
            case LCD_CMD_MADCTL:
                is_cmd_overwritten = true;
                st77916->madctl_val = ((uint8_t *)init_cmds[i].data)[0];
                break;
            case LCD_CMD_COLMOD:
                is_cmd_overwritten = true;
                st77916->colmod_val = ((uint8_t *)init_cmds[i].data)[0];
                break;
            default:
                is_cmd_overwritten = false;
                break;
            }

            if (is_cmd_overwritten) {
                is_cmd_overwritten = false;
                LOGW(TAG, "The %02Xh command has been used and will be overwritten by external initialization sequence", init_cmds[i].cmd);
            }
        }
*/
        // Send command
        QD_WR(pM2SM, init_cmds[i].cmd, (uint8_t*) init_cmds[i].data, init_cmds[i].data_bytes);
        //tx_param(st77916, io, init_cmds[i].cmd, init_cmds[i].data, init_cmds[i].data_bytes);
        HAL_Delay(init_cmds[i].delay_ms);
/*
        // Check if the current cmd is the "command set" cmd
        if ((init_cmds[i].cmd == ST77916_CMD_SET)) {
            is_user_set = ((uint8_t *)init_cmds[i].data)[0] == ST77916_PARAM_SET ? true : false;
        }
*/
    }
    //LOGD(TAG, "send init commands success");

    return ;//OK;
}


