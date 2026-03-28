/*
 * lcd_i2c.c
 *
 *  Created on: 20-Mar-2026
 *      Author: vasu
 */

#include "lcd_i2c.h"
#include "stddef.h"
#include "stdio.h"

static I2C_HandleTypeDef *lcd_i2c; //i2c handle passed from main
static uint8_t lcd_backlight = LCD_BL_BIT; //backlight on by default

static void LCD_I2C_Write(uint8_t data)
{
	HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDR_WRITE, &data, 1, HAL_MAX_DELAY);
}

static void LCD_I2C_PulseEnable(uint8_t data)
{
	LCD_I2C_Write(data | LCD_EN_BIT | lcd_backlight); //EN HGH
	HAL_Delay(1U);
	LCD_I2C_Write((data & ~LCD_EN_BIT) | lcd_backlight); //EN LOW
	HAL_Delay(1U);
}

static void LCD_I2C_WriteNibble(uint8_t nibble)
{
	LCD_I2C_PulseEnable(nibble);
}

static void LCD_I2C_Send(uint8_t byte, uint8_t rs)
{
	uint8_t upper = (byte & 0xF0) | rs;
	uint8_t lower = ((byte & 0x0F) << 4) | rs;

	LCD_I2C_WriteNibble(upper);
	LCD_I2C_WriteNibble(lower);

	HAL_Delay(2U);
}

void LCD_I2C_Init(I2C_HandleTypeDef *hi2c)
{
	lcd_i2c = hi2c; //stores handle for all future calls

	HAL_Delay(50U); //wait for LCD power-on >15ms

	/*All pins low to start*/
	LCD_I2C_Write(lcd_backlight);

	HAL_Delay(20U);

	/*---Sync seq at nibble only, no RS---*/
	LCD_I2C_WriteNibble(0x30); //sync nibble 1
	HAL_Delay(5U);             // >4.1 ms

	LCD_I2C_WriteNibble(0x30); //sync nibble 2
	HAL_Delay(1U);             // >100 micro sec

	LCD_I2C_WriteNibble(0x30); //sync nibble 3
	HAL_Delay(1U);

	LCD_I2C_WriteNibble(0x20); //switch to 4-bit mode
	HAL_Delay(1U);


	/* ---- Standard init commands via full two-nibble sends ---- */
	LCD_I2C_SendCommand(LCD_CMD_4BIT);
	LCD_I2C_SendCommand(LCD_CMD_DISPLAY_OFF);
	LCD_I2C_SendCommand(LCD_CMD_CLEAR);
	LCD_I2C_SendCommand(LCD_CMD_ENTRY_MODE);
	LCD_I2C_SendCommand(LCD_CMD_DISPLAY_ON);

}

void LCD_I2C_SendCommand(uint8_t cmd)
{
	LCD_I2C_Send(cmd, 0x00); //RS = 0 -> Instruction Register
}

void LCD_I2C_SendData(uint8_t data)
{
	LCD_I2C_Send(data, LCD_RS_BIT); //RS = 0 -> Data Register
}

void LCD_I2C_Clear(void)
{
	LCD_I2C_SendCommand(LCD_CMD_CLEAR);
	HAL_Delay(2U);
}

void LCD_I2C_Home(void)
{
	LCD_I2C_SendCommand(LCD_CMD_HOME);
	HAL_Delay(2U);
}

void LCD_I2C_SetCursor(uint8_t row, uint8_t col)
{
	if(row == 0){
		LCD_I2C_SendCommand(0x80 + col); //line 1 starts at 0x80
	} else {
		LCD_I2C_SendCommand(0xC0 + col); //line 2 starts at 0XC0
	}
}

void LCD_I2C_Print(const char *str)
{
	if(str == NULL){
		return;
	}
	while(*str != '\0'){
		LCD_I2C_SendData((uint8_t)*str);
		str++;
	}
}

void LCD_I2C_PrintLine1(const char *str)
{
	LCD_I2C_Clear();
	LCD_I2C_SetCursor(0U, 0U);
	LCD_I2C_Print(str);
}

void LCD_I2C_PrintLine2(const char *str)
{
	LCD_I2C_SetCursor(1U, 0U);
	LCD_I2C_Print(str);
}

void LCD_I2C_PrintFloat(float value, uint8_t decimal_places)
{
	char buffer[16];
	sprintf(buffer, "%.*f", decimal_places, value);
	LCD_I2C_Print(buffer);
}

void LCD_I2C_BacklightOn(void)
{
	lcd_backlight = LCD_BL_BIT;
	LCD_I2C_Write(lcd_backlight);
}

void LCD_I2C_BacklightOff(void)
{
	lcd_backlight = 0x00;
	LCD_I2C_Write(lcd_backlight);
}














