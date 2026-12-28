#ifndef UART_H
#define UART_H

#include <stdint.h>

#define CRC08_INIT (0xff)
extern uint8_t rx_buf[3],tx_buf[1];
extern const uint8_t CRC08_Table[256];
extern volatile float target_angle;


void StartTask06(void *argument);
uint8_t CRC08_Calculate(uint8_t *Data, uint32_t Lenth );

#endif