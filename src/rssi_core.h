/***************************************************************************//**
 *   @file   rssi_core.h
 *   @brief  Header file for RSSI Core Driver.
********************************************************************************
 * Copyright 2023(c) Analog Devices, Inc.
*******************************************************************************/
#ifndef __RSSI_CORE_H__
#define __RSSI_CORE_H__

/******************************************************************************/
/***************************** Include Files **********************************/
/******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

/******************************************************************************/
/********************** Macros and Constants Definitions **********************/
/******************************************************************************/

// Register offsets (byte addresses)
#define RSSI_REG_VERSION  0x000
#define RSSI_REG_ID       0x004
#define RSSI_REG_SCRATCH  0x008
#define RSSI_REG_CTRL     0x010
#define RSSI_REG_RESULT   0x014
#define REG_RSSI_STAT        0x18

// Control register bit fields
#define RSSI_ENABLE  (1 << 0)
#define RSSI_MODE    (1 << 1)      // 0=block, 1=sliding
#define RSSI_N_SHIFT 4
#define RSSI_N_MASK  (0xF << 4)


// Initialization
void rssi_init(uint32_t base_addr, bool sliding_mode, uint8_t averaging_n);
// Basic control
void rssi_enable(uint32_t base_addr);
void rssi_disable(uint32_t base_addr);
bool rssi_is_enabled(uint32_t base_addr);

// Configuration
void rssi_set_mode(uint32_t base_addr, bool sliding_mode);
bool rssi_get_mode(uint32_t base_addr);
void rssi_set_averaging(uint32_t base_addr, uint8_t n);
uint8_t rssi_get_averaging(uint32_t base_addr);

// Data reading
uint32_t rssi_read_result(uint32_t base_addr);
bool rssi_is_data_ready(uint32_t base_addr);  // from STAT register (bit 0 example)

// Identification & test
uint32_t rssi_get_version(uint32_t base_addr);
uint32_t rssi_get_id(uint32_t base_addr);
void rssi_scratch_write(uint32_t base_addr, uint32_t value);
uint32_t rssi_scratch_read(uint32_t base_addr);
bool rssi_scratch_test(uint32_t base_addr, uint32_t test_value);
int rssi_wait_for_data_us(uint32_t base_addr, uint32_t timeout_us);
void delay_us(uint32_t microseconds);







// Configure: Sliding window, 256 samples (N=8), enable
//void rssi_init(uint32_t base) ;

// Read RSSI power value
//uint32_t rssi_read(uint32_t base) ;







//uint32_t status = Xil_In32(AXI_RSSI_BASEADDR + REG_RSSI_STAT);
//bool is_full = (status & 0x1) != 0;
//
//if (is_full) {
//    uint32_t val = Xil_In32(AXI_RSSI_BASEADDR + REG_RSSI_VAL);
//    // Process valid RSSI
//}


#endif /* __RSSI_CORE_H__ */
