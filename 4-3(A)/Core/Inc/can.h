#ifndef __CAN_H
#define __CAN_H

#include "main.h"

#define CAN_NODE_ID 0x125

extern CAN_RxHeaderTypeDef rx_header;

void can_filter(void);
HAL_StatusTypeDef CAN_send(uint32_t MOTOR_ID, CAN_TxHeaderTypeDef *TX,uint8_t *tx_buf, uint8_t order);

#endif
