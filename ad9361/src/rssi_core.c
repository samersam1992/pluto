



#include "rssi_core.h"
#include <xtime_l.h>  // for XTime (in Vitis)
#include <xil_io.h>

// ---------- Initialization ----------
void rssi_init(uint32_t base_addr, bool sliding_mode, uint8_t averaging_n) {
    uint32_t ctrl = 0;
    if (sliding_mode)
        ctrl |= RSSI_MODE;
    if (averaging_n > 12) averaging_n = 12;
    ctrl |= (averaging_n << RSSI_N_SHIFT);
    // Do NOT enable here – separate function
    Xil_Out32(base_addr + RSSI_REG_CTRL, ctrl);
}

// ---------- Enable / Disable ----------
void rssi_enable(uint32_t base_addr) {
    uint32_t ctrl = Xil_In32(base_addr + RSSI_REG_CTRL);
    ctrl |= RSSI_ENABLE;
    Xil_Out32(base_addr + RSSI_REG_CTRL, ctrl);
}

void rssi_disable(uint32_t base_addr) {
    uint32_t ctrl = Xil_In32(base_addr + RSSI_REG_CTRL);
    ctrl &= ~RSSI_ENABLE;
    Xil_Out32(base_addr + RSSI_REG_CTRL, ctrl);
}

bool rssi_is_enabled(uint32_t base_addr) {
    return (Xil_In32(base_addr + RSSI_REG_CTRL) & RSSI_ENABLE) != 0;
}

// ---------- Mode (block / sliding) ----------
void rssi_set_mode(uint32_t base_addr, bool sliding_mode) {
    uint32_t ctrl = Xil_In32(base_addr + RSSI_REG_CTRL);
    if (sliding_mode)
        ctrl |= RSSI_MODE;
    else
        ctrl &= ~RSSI_MODE;
    Xil_Out32(base_addr + RSSI_REG_CTRL, ctrl);
}

bool rssi_get_mode(uint32_t base_addr) {
    return (Xil_In32(base_addr + RSSI_REG_CTRL) & RSSI_MODE) != 0;
}

// ---------- Averaging factor N ----------
void rssi_set_averaging(uint32_t base_addr, uint8_t n) {
    if (n > 15) n = 15;
    uint32_t ctrl = Xil_In32(base_addr + RSSI_REG_CTRL);
    ctrl &= ~RSSI_N_MASK;
    ctrl |= (n << RSSI_N_SHIFT);
    Xil_Out32(base_addr + RSSI_REG_CTRL, ctrl);
}

uint8_t rssi_get_averaging(uint32_t base_addr) {
    uint32_t ctrl = Xil_In32(base_addr + RSSI_REG_CTRL);
    return (ctrl & RSSI_N_MASK) >> RSSI_N_SHIFT;
}

// ---------- Result reading ----------
uint32_t rssi_read_result(uint32_t base_addr) {
    // Assume lower 16 bits hold RSSI value (signed, in dBm or raw)
    uint32_t val = Xil_In32(base_addr + RSSI_REG_RESULT);
    return val;
}

// Status register: example bit 0 = data ready (adjust if different)
#define RSSI_STAT_DATA_RDY (1 << 0)

bool rssi_is_data_ready(uint32_t base_addr) {
    return (Xil_In32(base_addr + REG_RSSI_STAT) & RSSI_STAT_DATA_RDY) != 0;
}

// ---------- Identification & test ----------
uint32_t rssi_get_version(uint32_t base_addr) {
    return Xil_In32(base_addr + RSSI_REG_VERSION);
}

uint32_t rssi_get_id(uint32_t base_addr) {
    return Xil_In32(base_addr + RSSI_REG_ID);
}

void rssi_scratch_write(uint32_t base_addr, uint32_t value) {
    Xil_Out32(base_addr + RSSI_REG_SCRATCH, value);
}

uint32_t rssi_scratch_read(uint32_t base_addr) {
    return Xil_In32(base_addr + RSSI_REG_SCRATCH);
}

bool rssi_scratch_test(uint32_t base_addr, uint32_t test_value) {
    rssi_scratch_write(base_addr, test_value);
    return rssi_scratch_read(base_addr) == test_value;
}

#include <xil_printf.h>

int rssi_wait_for_data_us(uint32_t base_addr, uint32_t timeout_us) {
    XTime start, now;
    XTime_GetTime(&start);
   // uint8_t count=0;
    do {
        if (rssi_is_data_ready(base_addr))
        	//count++;
        //xil_printf("count: %d\n", count);
            return 0;   // success
        XTime_GetTime(&now);
    } while ((now - start) < timeout_us);
    return -1;          // timeout
}

void delay_us(uint32_t microseconds) {
    XTime start, current;
    XTime_GetTime(&start);
    do {
        XTime_GetTime(&current);
    } while ((current - start) < microseconds);
}

//void rssi_init(uint32_t base) {
//    uint32_t ctrl = RSSI_ENABLE | RSSI_MODE | (10 << RSSI_N_SHIFT);
//    Xil_Out32(base + RSSI_REG_CTRL, ctrl);
//}
//
//// Read RSSI power value
//uint32_t rssi_read(uint32_t base) {
//    return Xil_In32(base + RSSI_REG_RESULT);
//}
