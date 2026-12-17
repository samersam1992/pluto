#ifndef UART_CORE_H
#define UART_CORE_H

#include "xstatus.h"
#include "xuartps.h"
#include <stdint.h>

int UART_Init(u16 device_id, u32 baud_rate);
int UART_EnableConsoleISR(u16 uart_id, u32 baud, u16 intc_id, u32 irq);

int UART_SendByte(u8 data);
int UART_SendString(const char *str);
int UART_SendBuffer(const u8 *buf, u32 len);
int UART_SendFormatted(const char *fmt, ...);
void UART_WaitTxComplete(void);

int UART_ReceiveByte(u8 *data);
u32 UART_ReceiveBuffer(u8 *buf, u32 len, u32 timeout_ms);
int UART_IsDataAvailable(void);
void UART_FlushRx(void);

int UART_SetCallback(XUartPs_Handler h, void *ref);
void UART_EnableInterrupts(u32 mask);
void UART_DisableInterrupts(u32 mask);
int UART_SetupInterrupts(u16 intc_id, u32 uart_irq);

int UART_CommandReady(void);
void UART_ProcessPendingCommand(void);
void UART_SetDebug(int enable);



#ifdef UART_DEBUG_ECHO
int UART_EnableEchoISR(u16 uart_id, u32 baud, u16 intc_id, u32 irq);
#endif

#endif
