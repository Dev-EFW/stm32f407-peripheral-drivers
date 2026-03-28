/*
 * sysClk.c
 *
 *  Created on: Mar 24, 2026
 *      Author: KS0C131504
 */
#include "sysClk.h"
#include "stm32f4xx.h"
#include <stdint.h>

/* order used for writing:
 * HSI Ready -> FLASH latency set -> PLL Configured -> PLL locked ->
 * Bus dividers set -> Switch to PLL -> Confirm switch
 */
void sysClk_Config(void)
{
	//Enable Power Clock
	RCC->APB1ENR |= RCC_APB1ENR_PWREN;

	//Voltage scale 1
	PWR->CR |= PWR_CR_VOS;

	//ENABLE HSI
	RCC->CR |= RCC_CR_HSION;
	while (!(RCC->CR & RCC_CR_HSIRDY));//WAIT UNTIL HSIRDY = 1

	//Disable PLL before touching PLLCFGR(required by H/W) => PLLON = 0
	RCC->CR &= ~(RCC_CR_PLLON);
	while (RCC->CR & RCC_CR_PLLRDY);

	//Configure Flag for 1WS(Wait State)
	FLASH->ACR &= ~(FLASH_ACR_LATENCY);//clear latency bits
	//LATENCY = 1, Enable: pre-fetch, instruction cache, data cache
	FLASH->ACR |= (FLASH_ACR_LATENCY_1WS | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN);

	//CLEAR EVERYTHING(PLLCFGR) FIRST
	RCC->PLLCFGR = 0;
	RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC_HSI;
	RCC->PLLCFGR |= (8 << RCC_PLLCFGR_PLLM_Pos);//PLLM = 8
	RCC->PLLCFGR |= (96 << RCC_PLLCFGR_PLLN_Pos);//PLLN = 96
	RCC->PLLCFGR |= (0 << RCC_PLLCFGR_PLLP_Pos);//PLLP = 00 => /2
	RCC->PLLCFGR |= (7 << RCC_PLLCFGR_PLLQ_Pos);//PLLQ = 7 (change it to 4 for USB(because USB needs stable/accurate clock)

	//ENABLE PLL AND WAIT FOR LOCK
	RCC->CR |= RCC_CR_PLLON;
	while(!(RCC->CR & RCC_CR_PLLRDY));//WAIT TILL PLLRDY = 1

	//Configure Bus Pre-scalers -> HPRE: AHB prescaler, PPRE1: APB Low speed prescaler (APB1), PPRE2: APB high-speed prescaler (APB2)
	RCC->CFGR &= ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2);
	//HPRE = 1000: system clock divided by 2 -> HCLK = SYSCLK/2 = 48MHZ
	//PPRE1 = 100: AHB clock divided by 2 -> HCLK/2 = 24MHZ
	//PPRE2 = 100: AHB clock divided by 2 -> HCLK/2 = 24MHZ
	RCC->CFGR |= (RCC_CFGR_HPRE_DIV2 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV2);

	//Switch SYSCLK source to PLL 00: System clock (SYSCLK) selected
	RCC->CFGR |= RCC_CFGR_SW_PLL;//SW 10: PLL selected as system clock
	while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL); //wait SWS = 10:  PLL used as the system clock

}


