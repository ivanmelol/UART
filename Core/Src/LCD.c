/*
 * LCD.h
 *
 *  Created on: 18/03/2026
 *      Author: orden
 */

/*
 * LCD.c
 *
 *  Created on: 18/03/2026
 *      Author: orden
 */
#include "LCD.h"

/*
CONFIGURACIÓN DE PINES

RS -> PA0
E  -> PA1

D4 -> PA4
D5 -> PA5
D6 -> PA6
D7 -> PA7
*/

#define LCD_PORT GPIOA

#define RS_PIN (1<<0)
#define E_PIN  (1<<1)

#define DATA_MASK ((1<<4)|(1<<5)|(1<<6)|(1<<7))

/*--------------------------------*/
static void LCD_Delay(void)
{
    for(volatile int i=0;i<200;i++);
}

/*--------------------------------*/
static void LCD_Enable(void)
{
    LCD_PORT->BSRR = E_PIN;
    LCD_Delay();
    LCD_PORT->BSRR = (E_PIN<<16);
}

/*--------------------------------*/
static void LCD_Write4(uint8_t nibble)
{
    uint32_t set = 0;
    uint32_t reset = DATA_MASK;

    set |= (nibble & 0x01) ? (1<<4) : 0;
    set |= (nibble & 0x02) ? (1<<5) : 0;
    set |= (nibble & 0x04) ? (1<<6) : 0;
    set |= (nibble & 0x08) ? (1<<7) : 0;

    LCD_PORT->BSRR = (reset<<16) | set;

    LCD_Enable();
}

/*--------------------------------*/
void LCD_Command(uint8_t cmd)
{
    LCD_PORT->BSRR = (RS_PIN<<16);

    LCD_Write4(cmd>>4);
    LCD_Write4(cmd&0x0F);

    LCD_Delay();
}

/*--------------------------------*/
void LCD_Data(uint8_t data)
{
    LCD_PORT->BSRR = RS_PIN;

    LCD_Write4(data>>4);
    LCD_Write4(data&0x0F);

    LCD_Delay();
}

/*--------------------------------*/
void LCD_Init(void)
{
    LCD_Delay();

    LCD_Write4(0x03);
    LCD_Delay();

    LCD_Write4(0x03);
    LCD_Delay();

    LCD_Write4(0x03);
    LCD_Delay();

    LCD_Write4(0x02);

    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);

    LCD_Delay();
}

/*--------------------------------*/
void LCD_Clear(void)
{
    LCD_Command(0x01);
}

/*--------------------------------*/
void LCD_Home(void)
{
    LCD_Command(0x02);
}

/*--------------------------------*/
void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr;

    if(row==0)
        addr = 0x80 + col;
    else
        addr = 0xC0 + col;

    LCD_Command(addr);
}

/*--------------------------------*/
void LCD_WriteChar(char c)
{
    LCD_Data(c);
}

/*--------------------------------*/
void LCD_WriteString(char *str)
{
    while(*str)
    {
        LCD_Data(*str++);
    }
}


