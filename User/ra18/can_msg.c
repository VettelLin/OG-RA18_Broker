/*
 * can_msg.c
 *
 *  Created on: May 9, 2025
 *      Author: abel
 */


#include "can_msg.h"



static inline int can_replymsg(uint16_t canId, uint8_t *txbuff, uint8_t dsize)
{
	return can_sendStdMessage(&hcan, canId | 0x80, txbuff, dsize);
}



void can_user_RxCallback(CAN_HandleTypeDef *hcan, CAN_RxHeaderTypeDef *pHead, uint8_t *rxbuff)
{
	int ret = 0;
	uint32_t canid;
	uint8_t *rxdata;
	uint8_t rxlen;

	if(pHead->RTR || pHead->DLC==0){
		return;
	}

	if(pHead->IDE){
		canid = pHead->ExtId;
	}else{
		canid = pHead->StdId;
	}

	rxdata = rxbuff;
	rxlen = pHead->DLC;

	heatdock_response_handler((canid >> 8) & 0xf, canid & 0xff, rxdata, rxlen);


}
