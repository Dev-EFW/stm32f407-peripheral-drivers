/*
 * tim2isr.c
 *
 *  Created on: Mar 24, 2026
 *      Author: KS0C131504
 */
#include "tim2.h"
#include "stm32f4xx.h"
#include <stdint.h>

volatile uint32_t seconds = 0;

void tim2_Init(void)
{
	//Enable the clock for TIM2
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	//clear the timer counter
	TIM2->CNT = 0;
	/* ARR + 1 = required time * HClk/prescaler
	 * ARR + 1 = required time(1sec) * 48,000,000/48000 => 1000*/
	//Calculate and load prescaler value
	/* Prescaler: 48 MHz / 48000 = 1 kHz (1 ms) */
	TIM2->PSC = 48000 - 1;
	/*Tout = (ARR)(Prescaler)/HClk
	 *Tout = (1000)(48,000)/48,000,000 = 1 sec*/
	 //load ARR value
	 /* Auto-reload: 1000 ms = 1 second */
	TIM2->ARR = 1000 - 1;
	/* Load PSC and ARR immediately */
	TIM2->EGR = TIM_EGR_UG;
	//Enable update interrupt
	TIM2->DIER |= TIM_DIER_UIE;
	//Enable TIM2 in NVIC
//	NVIC_SetPriority(TIM2_IRQn, 1);
//	NVIC_EnableIRQ(TIM2_IRQn);
	/* Enable the Selected IRQ Channels --------------------------------------*/
	 NVIC->ISER[TIM2_IRQn >> 0x05] = (uint32_t)0x01 << (TIM2_IRQn & (uint8_t)0x1F);
	//Enable the timer counter
	TIM2->CR1 |= TIM_CR1_CEN;

}

void TIM2_IRQHandler(void)
{
	if(TIM2->SR & TIM_SR_UIF)
	{
		TIM2->SR &= ~TIM_SR_UIF;//clear flag
		seconds++;
	}
}




