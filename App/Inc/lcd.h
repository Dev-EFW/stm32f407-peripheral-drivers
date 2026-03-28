/*
 * ........lcd.h........
 *
 *  Created on: Mar 12, 2026
 *.......PIN MAPPING for F407........
 * 		RS	  -->PB4
 * 		EN	  -->PB3
 * 		RW	  -->GND(WRITE-ONLY)
 * 		D0-D7 -->PD0-PD7
 */
#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"

#define LCD_MODE  4  /*8 = 8-bit mode,  4 = 4-bit mode*/

#define LCD_CMD_CLEAR 			0X01
#define LCD_CMD_HOME  			0X02
#define LCD_CMD_ENTRY_MODE  	0X06//INCREMENT CURSOR, NO DISPLAY SHIFT
#define LCD_CMD_DISPLAY_OFF 	0X08//DISPLAY-->OFF
#define LCD_CMD_DISPLAY_ON 		0X0C//DISPLAY--->ON, CURSOR,BLINK --->OFF
#define LCD_CMD_DISPLAY_ON_CUR 	0X0E//DISPLAY,CURSOR--->ON, BLINK--->OFF
#define LCD_CMD_8BIT 			0X38//8-BIT, 2-LINE, 5X8
#define LCD_CMD_4BIT 			0X28//4-BIT, 2-LINE, 5X8
#define LCD_CMD_SHIFT_CURSOR_L 	0X10//MOVE CURSOR LEFT
#define LCD_CMD_SHIFT_CURSOR_R 	0X14//MOVE CURSOR RIGHT
#define LCD_CMD_SHIFT_DISP_L	0X18//SHIFT DISPLAY LEFT
#define LCD_CMD_SHIFT_DISP_R 	0X1C//SHIFT DISPLAY RIGHT0

#define LCD_LINE1_ADDR 0X00
#define LCD_LINE2_ADDR 0X40

void LCD_Init(void);

void LCD_SendCommand(uint8_t cmd);

void LCD_SendData(uint8_t data);

void LCD_Clear(void);

void LCD_Home(void);

void LCD_SetCursor(uint8_t row, uint8_t col);

void LCD_Print(const char *str);

void LCD_PrintLine1(const char *str);

void LCD_PrintLine2(const char *str);












#endif /* INC_LCD_H_ */
