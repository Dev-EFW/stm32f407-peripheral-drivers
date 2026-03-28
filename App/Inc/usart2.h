/*
 * usart2.h
 *
 *  Created on: Mar 17, 2026
 *      Author: KS0C131504
 */

#ifndef INC_USART2_H_
#define INC_USART2_H_

#include "main.h"

void usart2_Init(void);

void usart2_transmit(uint8_t byte);

void usart2_send_string(const char *s);

uint8_t usart2_receive(uint8_t *data);

uint32_t my_RCC_GetHCLKFreq(void);

uint32_t my_RCC_GetPCLKFreq(void);

void UART_SetBaudrate(UART_HandleTypeDef *myUart);



#endif /* INC_USART2_H_ */
