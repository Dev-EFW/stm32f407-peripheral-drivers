/*
 * lcd.c
 * 16x2 LCD driver, 8-bit and 4-bit mode
 *
 *  Created on: Mar 12, 2026
 *      Author: Dev_EFW
 */
#include "lcd.h"
#include <stddef.h>
#include <stdio.h>

#define US_LOOPS 12U //48000000/4000000(HCLK) => 12

/*..............delay..............*/
static void LCD_Delay_us(uint32_t us)
{
	for(uint32_t i=0; i<us; i++){
		for(volatile uint32_t j = 0; j<US_LOOPS; j++){
			__NOP();
		}
	}
}

/*------GPIO RS,EN PINState------*/
static void LCD_setRS(GPIO_PinState state)
{
	HAL_GPIO_WritePin(RS_GPIO_Port, RS_Pin, state);
}

static void LCD_SetEN(GPIO_PinState state)
{
	HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, state);
}

/*-------Enabling Pulse SET and RESET with a delay required for LCD to settle down-----*/
static void LCD_PulseEnable(void)
{
	LCD_SetEN(GPIO_PIN_SET);
	LCD_Delay_us(2U); //EN stays HIGH for 2MicroSec
	LCD_SetEN(GPIO_PIN_RESET);
	LCD_Delay_us(2U); //EN stays LOW for 2MicreSec
}

/*--------8-bit mode: writes all 8-bits at once across D0-D7-------*/
#if LCD_MODE == 8

static void LCD_WriteDataBus(uint8_t data)
{
	HAL_GPIO_WritePin(D0_GPIO_Port, D0_Pin, (data >> 0U) & 0x01U);
	HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, (data >> 1U) & 0x01U);
	HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, (data >> 2U) & 0x01U);
    HAL_GPIO_WritePin(D3_GPIO_Port, D3_Pin, (data >> 3U) & 0x01U);

	HAL_GPIO_WritePin(D4_GPIO_Port, D4_Pin, (data >> 4U) & 0x01U);
	HAL_GPIO_WritePin(D5_GPIO_Port, D5_Pin, (data >> 5U) & 0x01U);
	HAL_GPIO_WritePin(D6_GPIO_Port, D6_Pin, (data >> 6U) & 0x01U);
	HAL_GPIO_WritePin(D7_GPIO_Port, D7_Pin, (data >> 7U) & 0x01U);

}

/*--------4-bit mode: writes only upper nibble on D4-D7
 *        called twice per byte at upper nibble first, then lower nibble-------*/
#elif LCD_MODE == 4

static void LCD_WriteNibble(uint8_t nibble)
{
	HAL_GPIO_WritePin(D4_GPIO_Port, D4_Pin, (nibble >> 0U) & 0x01U);
	HAL_GPIO_WritePin(D5_GPIO_Port, D5_Pin, (nibble >> 1U) & 0x01U);
	HAL_GPIO_WritePin(D6_GPIO_Port, D6_Pin, (nibble >> 2U) & 0x01U);
	HAL_GPIO_WritePin(D7_GPIO_Port, D7_Pin, (nibble >> 3U) & 0x01U);
}

#endif


/*-----LCD_Send Sequence-----
 *     SET RS if RS=0 => Instruction Register ---> Takes LCD Command
 *            if RS=1 => Data Register ---> Takes the character data
 *     Write to the Data Bus
 *     Enable the Pulse for the LCD
 *     Set the Delay of 2ms the LCD register requires atleast 1.52ms
 *     8-bit send: one WriteDataBus + one EN pulse per byte(1 byte = 8-bits)
 */
#if LCD_MODE == 8

static void LCD_Send(uint8_t byte, GPIO_PinState rs)
{
	LCD_setRS(rs);
	LCD_WriteDataBus(byte);
	LCD_PulseEnable();
	LCD_Delay_us(2000U); //2Millisec delay so that it covers every command(req: 1.52ms)
}
/* 4-bit send: two nibble writes + two EN pulses  per bytes
 *
 * Example at sending 0x38:
 * upper nibble: 0x38 >> 4   => 0x03 = 0011 at D7=0, D6=0, D5=1, D4=1
 * lower nibble: 0x38 & 0x0F => 0x08 = 1000 at D7=1, D6=0, D5=0, D4=0
 * */
#elif LCD_MODE == 4

static void LCD_Send(uint8_t byte, GPIO_PinState rs)
{
	LCD_setRS(rs);
	/*upper nibble first(bits 7-4)*/
	LCD_WriteNibble(byte >> 4);
	LCD_PulseEnable();

	/*lower nibble second(bits 3-0)*/
	LCD_WriteNibble(byte & 0x0F);
	LCD_PulseEnable();

	LCD_Delay_us(2000U); //2Millisec delay so that it covers every command(req: 1.52ms)
}

#endif

/*-----Initialization Sequence------
 *     Power ON
 *     3x Sync writes of 0x30
 *     Function Set  0x38
 *     Display OFF   0x08
 *     Clear         0x01
 *     Entry Mode    0x06
 *     Display ON    0x0C
 */
#if LCD_MODE == 8

void LCD_Init(void)
{
	/* idle start*/
	HAL_GPIO_WritePin(RS_GPIO_Port, RS_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);

	LCD_Delay_us(20000); //>15 ms power-on wait

	LCD_WriteDataBus(0x30U);//to set it in 8bit mode -> sync write 1
	LCD_PulseEnable();
	LCD_Delay_us(5000U); //5ms delay(LCD needs time to process) needs > 4.1ms

	LCD_WriteDataBus(0x30U);//to set it in 8bit mode -> sync write 2
	LCD_PulseEnable();
	LCD_Delay_us(200U); //2micro sec delay needs > 100micro sec

	LCD_WriteDataBus(0x30U);//to set it in 8bit mode -> sync write 3
	LCD_PulseEnable();
	LCD_Delay_us(200U); //2micro sec delay(now safe to continue with real commands)

	LCD_SendCommand(LCD_CMD_8BIT);
	LCD_SendCommand(LCD_CMD_DISPLAY_OFF);
	LCD_SendCommand(LCD_CMD_CLEAR);
	LCD_SendCommand(LCD_CMD_ENTRY_MODE);
	LCD_SendCommand(LCD_CMD_DISPLAY_ON);
}

/* ---- 4-bit sequence
 *
 * step 1: three nibble writes of 0x03(same as 8-bit sync but nibble only)
 * step 2: One nibble write of 0x02 to switch LCD to 4-bit mode
 * step 3: from here every command uses LCD_Send
 *
 * NOTE: D0-D3 are unconnected in 4-bit mode
 */
#elif LCD_MODE == 4

void LCD_Init(void)
{
	/* idle start*/
	HAL_GPIO_WritePin(RS_GPIO_Port, RS_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);

	LCD_Delay_us(20000); //>15 ms power-on wait

	LCD_WriteNibble(0x03U);//sync nibble 1
	LCD_PulseEnable();
	LCD_Delay_us(5000U); //5ms delay(LCD needs time to process) needs > 4.1ms

	LCD_WriteNibble(0x03U);//sync nibble 2
	LCD_PulseEnable();
	LCD_Delay_us(200U); //2micro sec delay needs > 100micro sec

	LCD_WriteNibble(0x03U);//sync nibble 3
	LCD_PulseEnable();
	LCD_Delay_us(200U); //2micro sec delay(now safe to continue with real commands)

	LCD_WriteNibble(0x02U);//switch to 4-bit mode
	LCD_PulseEnable();
	LCD_Delay_us(200U);

	/*from here LCD_Send handles two-nibble transfers*/
	LCD_SendCommand(LCD_CMD_4BIT);
	LCD_SendCommand(LCD_CMD_DISPLAY_OFF);
	LCD_SendCommand(LCD_CMD_CLEAR);
	LCD_SendCommand(LCD_CMD_ENTRY_MODE);
	LCD_SendCommand(LCD_CMD_DISPLAY_ON);
}

#endif

void LCD_SendCommand(uint8_t cmd)
{
	LCD_Send(cmd, GPIO_PIN_RESET); //RS=0 -->Instruction Register
}

void LCD_SendData(uint8_t data)
{
	LCD_Send(data, GPIO_PIN_SET); //RS=1 -->Data Register
}

void LCD_Clear(void)
{
	LCD_SendCommand(LCD_CMD_CLEAR);
	LCD_Delay_us(200U); //2ms delay
}

void LCD_Home(void)
{
	LCD_SendCommand(LCD_CMD_HOME);
	LCD_Delay_us(200U); //2ms delay
}

/*------Set Cursor Position------*/
void LCD_SetCursor(uint8_t row, uint8_t col)
{
	if(row == 0){
		LCD_SendCommand(0x80 + col);//r0c0
	}
	else{
		LCD_SendCommand(0xC0 + col);//r1c0
	}

}

/*-----Function for printing the String-----*/
void LCD_Print(const char *str)
{
	if(str == NULL){
		return;
	}
	while (*str!='\0'){
		LCD_SendData((uint8_t)*str);
		str++;
	}
}

/*-----This Function set the cursor position at R0(ROW0) and C0(COL0)-----*/
void LCD_PrintLine1(const char *str)
{
	LCD_Clear();
	LCD_SetCursor(0U, 0U);
	LCD_Print(str);
}

/*-----This Function set the cursor position at R1(ROW1) and C0(COL0)-----*/
void LCD_PrintLine2(const char *str)
{
	LCD_SetCursor(1U, 0U);
	LCD_Print(str);
}









