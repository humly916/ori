#include "main.h"
#include "can.h"
extern CAN_HandleTypeDef hcan;
extern volatile uint8_t flag;
extern volatile int16_t rx_temp;


CAN_RxHeaderTypeDef rx_header;
static uint16_t can_rx_error_count=0;
static uint16_t can_unexpected_frame_count=0;
void can_filter()
{
CAN_FilterTypeDef filter={0};
filter.FilterBank=0;
filter.FilterMode=CAN_FILTERMODE_IDMASK;
filter.FilterScale=CAN_FILTERSCALE_32BIT;
filter.FilterIdHigh=(uint16_t)(CAN_NODE_ID<<5);
filter.FilterIdLow=0;
filter.FilterMaskIdHigh=(uint16_t)(0x7FF<<5);
filter.FilterMaskIdLow =0x0006;
filter.FilterFIFOAssignment=CAN_FILTER_FIFO0;
filter.FilterActivation=ENABLE;
filter.SlaveStartFilterBank=14;
if (HAL_CAN_ConfigFilter(&hcan, &filter) != HAL_OK ||
HAL_CAN_Start(&hcan)!=HAL_OK||
HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING)!=HAL_OK)
 {
        Error_Handler();
 }
}
HAL_StatusTypeDef CAN_send(uint32_t MOTOR_ID,CAN_TxHeaderTypeDef *TX,uint8_t *tx_buf,uint8_t order){
uint32_t can_mailbox;
TX->StdId=MOTOR_ID;
TX->IDE=CAN_ID_STD;
TX->RTR=CAN_RTR_DATA;
TX->DLC=8;
tx_buf[0]=order;
return HAL_CAN_AddTxMessage(&hcan,TX,tx_buf,&can_mailbox);
}
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
uint8_t rx_data[8];
if (HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0,&rx_header,rx_data)!=HAL_OK)
{
can_rx_error_count++;
return;
}
if (rx_header.IDE!=CAN_ID_STD||
    rx_header.RTR!=CAN_RTR_DATA||
    rx_header.DLC!=8)
{
can_unexpected_frame_count++;
return;
}
if(rx_header.StdId!=CAN_NODE_ID)
{
can_unexpected_frame_count++;
return;
}
if (rx_data[0]==0x01)
rx_temp=(int16_t)((rx_data[1]<<8)|rx_data[2]);
flag=rx_data[0];
}