/**
 * @file uart_core.c
 * @brief UART console for AD9361 - ISR version matching console_get_command
 */

#include "uart_core.h"
#include "xparameters.h"
#include "xscugic.h"
#include "xil_exception.h"
#include <string.h>
#include <stdio.h>
#include "console.h"
#include "command.h"

static XUartPs UartPs;
static XScuGic Intc;
extern command cmd_list[];
extern const char cmd_no;

static char rx_buf[128];
static volatile uint32_t rx_pos = 0;
static volatile u8 rx_byte;
static int last_cr = 0;                  /* file‑scope, used in ISR */

static void uart_console_cb(void *ref, u32 event, u32 event_data);

/* ===== UART Functions ===== */
int UART_Init(u16 device_id, u32 baud_rate) {
    XUartPs_Config *cfg = XUartPs_LookupConfig(device_id);
    if (!cfg) return XST_FAILURE;
    if (XUartPs_CfgInitialize(&UartPs, cfg, cfg->BaseAddress) != XST_SUCCESS) return XST_FAILURE;
    if (XUartPs_SelfTest(&UartPs) != XST_SUCCESS) return XST_FAILURE;
    if (baud_rate > 0 && XUartPs_SetBaudRate(&UartPs, baud_rate) != XST_SUCCESS) return XST_FAILURE;
    XUartPs_SetOperMode(&UartPs, XUARTPS_OPER_MODE_NORMAL);
    return XST_SUCCESS;
}

int UART_SendByte(u8 data) {
    while (XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_SR_OFFSET) & XUARTPS_SR_TXFULL);
    XUartPs_WriteReg(UartPs.Config.BaseAddress, XUARTPS_FIFO_OFFSET, data);
    return XST_SUCCESS;
}

int UART_SendString(const char *str) {
    if (!str) return XST_FAILURE;
    while (*str) UART_SendByte((u8)*str++);
    return XST_SUCCESS;
}

int UART_SendBuffer(const u8 *buf, u32 len) {
    if (!buf || !len) return XST_FAILURE;
    for (u32 i = 0; i < len; i++) UART_SendByte(buf[i]);
    return XST_SUCCESS;
}

int UART_SendFormatted(const char *fmt, ...) {
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n > 0) UART_SendBuffer((u8*)buf, (u32)n);
    return XST_SUCCESS;
}

void UART_WaitTxComplete(void) {
    while (!(XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_SR_OFFSET) & XUARTPS_SR_TXEMPTY));
}

int UART_ReceiveByte(u8 *data) {
    if (!data) return XST_FAILURE;
    if (XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_SR_OFFSET) & XUARTPS_SR_RXEMPTY) return XST_FAILURE;
    *data = (u8)XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_FIFO_OFFSET);
    return XST_SUCCESS;
}

u32 UART_ReceiveBuffer(u8 *buf, u32 len, u32 timeout_ms) {
    if (!buf || !len) return 0;
    u32 got = 0, tout = 0, max = timeout_ms * 100;
    while (got < len) {
        if (UART_ReceiveByte(&buf[got]) == XST_SUCCESS) { got++; tout = 0; }
        else if (++tout >= max) break;
    }
    return got;
}

int UART_IsDataAvailable(void) {
    return !(XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_SR_OFFSET) & XUARTPS_SR_RXEMPTY);
}

void UART_FlushRx(void) {
    u8 dummy;
    while (!(XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_SR_OFFSET) & XUARTPS_SR_RXEMPTY))
        dummy = (u8)XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_FIFO_OFFSET);
}

int UART_SetCallback(XUartPs_Handler h, void *ref) {
    if (!h) return XST_FAILURE;
    XUartPs_SetHandler(&UartPs, h, ref);
    return XST_SUCCESS;
}

void UART_EnableInterrupts(u32 mask) {
    u32 cur = XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_IMR_OFFSET);
    XUartPs_WriteReg(UartPs.Config.BaseAddress, XUARTPS_IER_OFFSET, cur | (mask & XUARTPS_IXR_MASK));
}

void UART_DisableInterrupts(u32 mask) {
    u32 cur = XUartPs_ReadReg(UartPs.Config.BaseAddress, XUARTPS_IMR_OFFSET);
    XUartPs_WriteReg(UartPs.Config.BaseAddress, XUARTPS_IDR_OFFSET, cur & (mask & XUARTPS_IXR_MASK));
}

int UART_SetupInterrupts(u16 intc_id, u32 uart_irq) {
    XScuGic_Config *cfg = XScuGic_LookupConfig(intc_id);
    if (!cfg) return XST_FAILURE;
    if (XScuGic_CfgInitialize(&Intc, cfg, cfg->CpuBaseAddress) != XST_SUCCESS) return XST_FAILURE;
    Xil_ExceptionInit();
    Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT, (Xil_ExceptionHandler)XScuGic_InterruptHandler, &Intc);

    //XScuGic_SetPriorityTriggerType(&Intc, uart_irq, 0xA0, 0x3);
    //XScuGic_SetPriorityTriggerType(&Intc, uart_irq, 0x20, 0x3);   // priority 32
    XScuGic_SetPriorityTriggerType(&Intc, uart_irq, 0x0, 0x3);    // priority 0

    if (XScuGic_Connect(&Intc, uart_irq, (Xil_ExceptionHandler)XUartPs_InterruptHandler, &UartPs) != XST_SUCCESS) return XST_FAILURE;
    XScuGic_Enable(&Intc, uart_irq);
    Xil_ExceptionEnable();
    return XST_SUCCESS;
}

/* ===== ISR CALLBACK - Fixed version ===== */
//static void uart_console_cb(void *ref, u32 event, u32 event_data) {
//    (void)ref;
//
//    /* Only handle data reception events */
//    if (event != XUARTPS_EVENT_RECV_DATA && event != XUARTPS_EVENT_RECV_TOUT)
//        return;
//
//    /* Process every byte that triggered this interrupt */
//    for (u32 i = 0; i < event_data; i++) {
//        u8 byte;
//
//        /* The first byte is already in rx_byte from the previous receive request */
//        if (i == 0) {
//            byte = rx_byte;
//        } else {
//            /* Read subsequent bytes directly from the FIFO */
//            if (XUartPs_Recv(&UartPs, &byte, 1) != 1)
//                break;   /* Safety: should never happen */
//        }
//
//        char c = (char)byte;
//        // UART_SendByte(c);   /* Optional echo – enable for debugging */
//
//        /* --- Line detection and buffering --- */
//        if (c == '\r' || c == '\n') {
//            int process = 1;
//            if (c == '\n' && last_cr) process = 0;   /* LF after CR – ignore */
//            last_cr = (c == '\r') ? 1 : 0;
//
//            if (process && rx_pos > 0) {
//                /* Complete line received – process it */
//                char command[30];
//                unsigned int len = rx_pos;   /* characters before terminator */
//
//                memcpy(command, rx_buf, len);
//                command[len] = '\0';
//
//                /* Trim trailing whitespace */
//                while (len > 0 && (command[len-1] == '\r' || command[len-1] == '\n' ||
//                                   command[len-1] == ' '  || command[len-1] == '\t')) {
//                    command[--len] = '\0';
//                }
//
//                /* Trim leading whitespace */
//                unsigned int start = 0;
//                while (start < len && (command[start] == '\r' || command[start] == '\n' ||
//                                       command[start] == ' '  || command[start] == '\t')) {
//                    start++;
//                }
//                if (start > 0 && len > start) {
//                    memmove(command, command + start, len - start + 1);
//                    len -= start;
//                } else if (start >= len) {
//                    len = 0;
//                }
//
//                /* Append newline – required by console_check_commands */
//                command[len++] = '\n';
//                command[len] = '\0';
//
//                /* Execute command loop (exact copy from your working code) */
//                unsigned char cmd;
//                double param[5] = {0};
//                char param_no = 0;
//                int cmd_type;
//                unsigned char invalid_cmd = 0;
//
//                for (cmd = 0; cmd < cmd_no; cmd++) {
//                    param_no = 0;
//                    cmd_type = console_check_commands(command, cmd_list[cmd].name,
//                                                      param, &param_no);
//                    if (cmd_type == UNKNOWN_CMD) {
//                        invalid_cmd++;
//                    } else {
//                        cmd_list[cmd].function(param, param_no);
//                        break;
//                    }
//                }
//
//                if (invalid_cmd == cmd_no) {
//                    console_print("Invalid command!\n");
//                }
//
//                rx_pos = 0;   /* Reset line buffer */
//            } else {
//                /* Empty line or part of CRLF – just reset */
//                rx_pos = 0;
//            }
//        } else {
//            /* Normal character – store in buffer if space remains */
//            if (rx_pos < sizeof(rx_buf) - 1) {
//                rx_buf[rx_pos++] = c;
//            } else {
//                /* Buffer full – discard character and optionally set overflow flag */
//                /* You could also print an error message, but avoid doing it here */
//            }
//            last_cr = 0;   /* not a line ending, so clear last_cr */
//        }
//    }
//
//    /* Re‑arm the receiver for the next byte(s) */
//    XUartPs_Recv(&UartPs, (u8*)&rx_byte, 1);
//}
//
//



/* ===== ISR CALLBACK - Fixed and robust ===== */
static void uart_console_cb(void *ref, u32 event, u32 event_data) {
    (void)ref;
    /* Only handle data reception events */
    if (event != XUARTPS_EVENT_RECV_DATA && event != XUARTPS_EVENT_RECV_TOUT)
    {
        XUartPs_Recv(&UartPs, (u8*)&rx_byte, 1);
    	return;
    }



    /* Process every byte that triggered this interrupt */
    for (u32 i = 0; i < event_data; i++) {
        u8 byte;

        /* The first byte is already in rx_byte from the previous receive request */
        if (i == 0) {
            byte = rx_byte;
        } else {
            /* Read subsequent bytes directly from the FIFO */
            if (XUartPs_Recv(&UartPs, &byte, 1) != 1)
                break;   /* Safety: should never happen */
        }

        char c = (char)byte;
        //

       // UART_SendByte(c);   /* Optional echo – enable for debugging */

        /* --- Line detection and buffering --- */
        if (c == '\r' || c == '\n') {
            int process = 1;
            if (c == '\n' && last_cr) process = 0;   /* LF after CR – ignore */
            last_cr = (c == '\r') ? 1 : 0;

            if (process && rx_pos > 0) {
                /* Complete line received – process it */
                char command[sizeof(rx_buf)];   /* large enough */
                unsigned int len = rx_pos;

                /* Prevent overflow of command[] */
                if (len >= sizeof(command))
                    len = sizeof(command) - 1;

                memcpy(command, rx_buf, len);
                command[len] = '\0';

                /* Trim trailing whitespace */
                while (len > 0 && (command[len-1] == '\r' || command[len-1] == '\n' ||
                                   command[len-1] == ' '  || command[len-1] == '\t')) {
                    command[--len] = '\0';
                }

                /* Trim leading whitespace */
                unsigned int start = 0;
                while (start < len && (command[start] == '\r' || command[start] == '\n' ||
                                       command[start] == ' '  || command[start] == '\t')) {
                    start++;
                }
                if (start > 0 && len > start) {
                    memmove(command, command + start, len - start + 1);
                    len -= start;
                } else if (start >= len) {
                    len = 0;
                }

                /* Append newline – required by console_check_commands */
                command[len++] = '\n';
                command[len] = '\0';

                /* Debug: print the command string (be careful not to cause recursion) */
//                UART_SendString("\r\n[DEBUG] Cmd: ");
//                UART_SendString(command);
//                UART_SendString("\r\n");

                /* Execute command loop (exact copy from your working code) */
                unsigned char cmd;
                double param[5] = {0};
                char param_no = 0;
                int cmd_type;
                unsigned char invalid_cmd = 0;

                for (cmd = 0; cmd < cmd_no; cmd++) {
                    param_no = 0;
                    cmd_type = console_check_commands(command, cmd_list[cmd].name,
                                                      param, &param_no);
                    if (cmd_type == UNKNOWN_CMD) {
                        invalid_cmd++;
                    } else {
                        cmd_list[cmd].function(param, param_no);
                        break;
                    }
                }

                if (invalid_cmd == cmd_no) {
                  // console_print("Invalid command!\n");
                }

                rx_pos = 0;   /* Reset line buffer */
            } else {
                /* Empty line or part of CRLF – just reset */
                rx_pos = 0;
            }
        } else {
            /* Normal character – store in buffer if space remains */
            if (rx_pos < sizeof(rx_buf) - 1) {
                rx_buf[rx_pos++] = c;
            } else {
                /* Buffer full – discard character (optional: set overflow flag) */
            }
            last_cr = 0;   /* not a line ending, so clear last_cr */
        }
    }

    /* Re‑arm the receiver for the next byte(s) */
    XUartPs_Recv(&UartPs, (u8*)&rx_byte, 1);
}


int UART_EnableConsoleISR(u16 uart_id, u32 baud, u16 intc_id, u32 irq) {
    rx_pos = 0;
    last_cr = 0;
    memset(rx_buf, 0, sizeof(rx_buf));

    if (UART_Init(uart_id, baud) != XST_SUCCESS) {
        return XST_FAILURE;
    }
    if (UART_SetCallback(uart_console_cb, NULL) != XST_SUCCESS) {
        return XST_FAILURE;
    }
    if (UART_SetupInterrupts(intc_id, irq) != XST_SUCCESS) {
        return XST_FAILURE;
    }


    /* Set receive FIFO trigger level to 1 byte */
    XUartPs_SetFifoThreshold(&UartPs, 1);

    UART_EnableInterrupts(XUARTPS_IXR_RXOVR | XUARTPS_IXR_TOUT);
    //UART_EnableInterrupts(XUARTPS_IXR_RXOVR | XUARTPS_IXR_RXFULL | XUARTPS_IXR_TOUT);
    (void)XUartPs_Recv(&UartPs, (u8*)&rx_byte, 1U);
    //console_print("XST SUCCESS \n");
    return XST_SUCCESS;
}

int UART_CommandReady(void) { return 0; }
void UART_ProcessPendingCommand(void) { }
void UART_SetDebug(int enable) { (void)enable; }

#ifdef UART_DEBUG_ECHO
static void uart_echo_cb(void *ref, u32 event, u32 event_data) {
    (void)ref;
    (void)XUartPs_Recv(&UartPs, (u8*)&rx_byte, 1U);
    if (event != XUARTPS_EVENT_RECV_DATA && event != XUARTPS_EVENT_RECV_TOUT) return;
    for (u32 i = 0; i < event_data; i++) {
        u8 b;
        if (XUartPs_Recv(&UartPs, &b, 1U) != 1U) break;
        UART_SendByte(b);
    }
}
int UART_EnableEchoISR(u16 uart_id, u32 baud, u16 intc_id, u32 irq) {
    if (UART_Init(uart_id, baud) != XST_SUCCESS) return XST_FAILURE;
    if (UART_SetCallback(uart_echo_cb, NULL) != XST_SUCCESS) return XST_FAILURE;
    if (UART_SetupInterrupts(intc_id, irq) != XST_SUCCESS) return XST_FAILURE;
    UART_EnableInterrupts(XUARTPS_IXR_TOUT | XUARTPS_IXR_RXOVR);
    (void)XUartPs_Recv(&UartPs, (u8*)&rx_byte, 1U);
    return XST_SUCCESS;
}
#endif
