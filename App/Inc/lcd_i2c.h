/*
 * lcd_i2c.h
 *
 *  Created on: 20-Mar-2026
 *      Author: vasu
 */

#ifndef INC_LCD_I2C_H_
#define INC_LCD_I2C_H_

#include "main.h"

#define LCD_I2C_ADDR          0x27  //i2c address
#define LCD_I2C_ADDR_WRITE    (LCD_I2C_ADDR << 1)//HAL needs 8-bit addr

#define LCD_RS_BIT     0X01U
#define LCD_RW_BIT     0X02U
#define LCD_EN_BIT     0X04U
#define LCD_BL_BIT     0X08U


#define LCD_CMD_CLEAR 			0X01
#define LCD_CMD_HOME  			0X02
#define LCD_CMD_ENTRY_MODE  	0X06//INCREMENT CURSOR, NO DISPLAY SHIFT
#define LCD_CMD_DISPLAY_OFF 	0X08//DISPLAY-->OFF
#define LCD_CMD_DISPLAY_ON 		0X0C//DISPLAY--->ON, CURSOR,BLINK --->OFF
#define LCD_CMD_DISPLAY_ON_CUR 	0X0E//DISPLAY,CURSOR--->ON, BLINK--->OFF
#define LCD_CMD_4BIT 			0X28//4-BIT, 2-LINE, 5X8
#define LCD_CMD_SHIFT_CURSOR_L 	0X10//MOVE CURSOR LEFT
#define LCD_CMD_SHIFT_CURSOR_R 	0X14//MOVE CURSOR RIGHT
#define LCD_CMD_SHIFT_DISP_L	0X18//SHIFT DISPLAY LEFT
#define LCD_CMD_SHIFT_DISP_R 	0X1C//SHIFT DISPLAY RIGHT0

void LCD_I2C_Init(I2C_HandleTypeDef *hi2c);

void LCD_I2C_SendCommand(uint8_t cmd);

void LCD_I2C_SendData(uint8_t data);

void LCD_I2C_Clear(void);

void LCD_I2C_Home(void);

void LCD_I2C_SetCursor(uint8_t row, uint8_t col);

void LCD_I2C_Print(const char *str);

void LCD_I2C_PrintLine1(const char *str);

void LCD_I2C_PrintLine2(const char *str);

void LCD_I2C_PrintFloat(float value, uint8_t decimal_places);

void LCD_I2C_BacklightOn(void);

void LCD_I2C_BacklightOff(void);






#endif /* INC_LCD_I2C_H_ */
