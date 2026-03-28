/*
 * usart2.c
 *
 *  Created on: Mar 16, 2026
 *      Author: KS0C131504
 */
#include "usart2.h"
#include "stm32f4xx.h"
//#include "stm32f4xx_hal_uart.h"
#include <stdint.h>

//#define pClk     24000000
//#define baudrate 115200
uint32_t my_RCC_GetHCLKFreq(void)
{
  return SystemCoreClock;
}

uint32_t my_RCC_GetPCLK1Freq(void)
{
  /* Get HCLK source and Compute PCLK1 frequency ---------------------------*/
  return (my_RCC_GetHCLKFreq() >> APBPrescTable[(RCC->CFGR & RCC_CFGR_PPRE1) >> RCC_CFGR_PPRE1_Pos]);
}


void UART_SetBaudrate(UART_HandleTypeDef *myUart)
{
	uint32_t pClk = my_RCC_GetPCLKFreq();
	//uint32_t baud = myUart->115200;

	myUart->Instance->BRR =  UART_BRR_SAMPLING16(pClk, 115200);
}

void usart2_Init(void)
{
	 //Enable the clock for GPIOA
	  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	  //Enable the clock for USART2
	  RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
	  //Setting the mode of GPIOA PIN 2(PA2) to Alernate Function(AF = 10)
	  GPIOA->MODER &= ~(1<<4);//USART TX-> PA2
	  GPIOA->MODER |= (1<<5);
	  //Setting the mode of GPIOA PIN 3(PA3) to Alernate Function(AF = 10)
	  GPIOA->MODER &= ~(1<<6);//USART RX-> PA3
	  GPIOA->MODER |= (1<<7);
	  //Setting the speed of PA2 to High Speed(11)->TX
	  GPIOA->OSPEEDR |= (3<<5);
	  //Setting the speed of PA3 to High Speed(11)->RX
	  GPIOA->OSPEEDR |= (3<<6);
	  //USART2 sits in AF7 for PA2,AF7 = 0111 ->TX
	  GPIOA->AFR[0] |= (7<<8);
	  //USART2 sits in AF7 for PA3,AF7 = 0111 ->RX
	  GPIOA->AFR[0] |= (7<<12);
	  //SETTING THE BAUD RATE TO 115200
	  //USART2->BRR |= ((16000000+(115200/2))/115200);//
	  //USART2->BRR |= ((pClk + (baudrate/2))/baudrate);
	  uint32_t pClk = my_RCC_GetPCLK1Freq();
	  USART2->BRR =  UART_BRR_SAMPLING16(pClk, 115200);
	  //USART2 TE(TRANSMITTER ENABLE)
	  USART2->CR1 |= USART_CR1_TE;
	  //USART2 RE(RECEIVER ENABLE)
	  USART2->CR1 |= USART_CR1_RE;
	  //USART ENABLE(UE)
	  USART2->CR1 |= USART_CR1_UE;
	  //wait for TC flag - idle frame has been sent, line is ready
	  while(!(USART2->SR & USART_SR_TC));

}

void usart2_transmit(uint8_t byte)
{
	if(!(USART2->SR & USART_SR_ORE));//clear overrun if it happened
	(void)USART2->DR;

	while(!(USART2->SR & USART_SR_TXE));//wait until DR is ready for next byte
	USART2->DR = byte;
}

void usart2_send_string(const char *s)
{
	while(*s)
		usart2_transmit((uint8_t)*s++);
}

uint8_t usart2_receive(uint8_t *data)
{
	if(!(USART2->SR & USART_SR_RXNE))
	return 0;//nothing received return immediately

	*data = (uint8_t)USART2->DR;
	return 1;
}




















