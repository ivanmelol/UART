/*
 * LCD.h
 *
 *  Created on: 18/03/2026
 *      Author: orden
 */

#ifndef SRC_LCD_H_
#define SRC_LCD_H_

#ifndef LCD_H
#define LCD_H

#include "stm32f1xx.h"
#include <stdint.h>

void LCD_Init(void);

void LCD_Command(uint8_t cmd);
void LCD_Data(uint8_t data);

void LCD_Clear(void);
void LCD_Home(void);

void LCD_SetCursor(uint8_t row, uint8_t col);

void LCD_WriteChar(char c);
void LCD_WriteString(char *str);

#endif

#endif /* SRC_LCD_H_ */
