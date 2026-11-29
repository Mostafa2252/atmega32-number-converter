/**
 * @file    LCD_Prg.c
 * @brief   16x2 character LCD (HD44780) driver
 * @details 4-bit mode: RS=PA1, EN=PA2, D4..D7=PA3..PA6, RW tied to GND.
 *          Every byte is sent as two nibbles (high first), each latched by an EN pulse.
 * Author : mostafa_younis
 * Embedded Software Engineer
 */

#include "StdTypes.h"
#include "DIO_Int.h"
#include "LCD_Cfg.h"
#include "LCD_Int.h"
#define F_CPU    8000000
#include <util/delay.h>

#if LCD_MODE== _4_bit

/* Sends a command byte (RS = 0): high nibble first, then low nibble */
void WriteIns(u8 ins)
{
	DIO_WritePin(RS,LOW);                 /* RS=0 -> instruction register */
	DIO_WritePin(D7,READ_BIT(ins,7));     /* high nibble -> D7..D4 */
	DIO_WritePin(D6,READ_BIT(ins,6));
	DIO_WritePin(D5,READ_BIT(ins,5));
	DIO_WritePin(D4,READ_BIT(ins,4));
	DIO_WritePin(EN,HIGH);                /* EN pulse: LCD latches data on the falling edge */
	_delay_ms(1);
	DIO_WritePin(EN,LOW);
	_delay_ms(1);
	DIO_WritePin(D7,READ_BIT(ins,3));     /* low nibble -> D7..D4 */
	DIO_WritePin(D6,READ_BIT(ins,2));
	DIO_WritePin(D5,READ_BIT(ins,1));
	DIO_WritePin(D4,READ_BIT(ins,0));
	DIO_WritePin(EN,HIGH);
	_delay_ms(1);
	DIO_WritePin(EN,LOW);
	_delay_ms(1);
}
/* Sends a data byte / character (RS = 1): same as WriteIns but to the data register */
void Writedata(u8 data){
	DIO_WritePin(RS,HIGH);                /* RS=1 -> data register (DDRAM/CGRAM) */
	DIO_WritePin(D7,READ_BIT(data,7));    /* high nibble */
	DIO_WritePin(D6,READ_BIT(data,6));
	DIO_WritePin(D5,READ_BIT(data,5));
	DIO_WritePin(D4,READ_BIT(data,4));
	DIO_WritePin(EN,HIGH);
	_delay_ms(1);
	DIO_WritePin(EN,LOW);
	_delay_ms(1);
	DIO_WritePin(D7,READ_BIT(data,3));    /* low nibble */
	DIO_WritePin(D6,READ_BIT(data,2));
	DIO_WritePin(D5,READ_BIT(data,1));
	DIO_WritePin(D4,READ_BIT(data,0));
	DIO_WritePin(EN,HIGH);
	_delay_ms(1);
	DIO_WritePin(EN,LOW);
	_delay_ms(1);
	
}
/* Initialization for 4-bit mode */
void LCD_Init(void)
{
	_delay_ms(50);        /* wait for LCD power-up (needs > 40 ms) */
	WriteIns(0x02);       /* switches the LCD from 8-bit to 4-bit interface */
	WriteIns(0x28);       /* function set: 4-bit, 2 lines, 5x8 font */
	WriteIns(0x0c);       /* display ON, cursor OFF, blink OFF */
	WriteIns(0x01);       /* clear display (takes about 1.6 ms) */
	_delay_ms(1);
	WriteIns(0x06);       /* entry mode: cursor moves right, no display shift */
	
}

#elif LCD_MODE== _8_bit

/* NOTE: 8-bit branch is not usable with the current LCD_Cfg.h
 * (no D0..D3 pins defined, and LCD_PORT is PC while the LCD is on PORTA) */
void WriteIns(u8 ins){
	DIO_WritePin(RS,LOW);
	DIO_WritePort(LCD_PORT,ins);
	DIO_WritePin(EN,HIGH);
	_delay_ms(1);
	DIO_WritePin(EN,LOW);
	_delay_ms(1);
}


void Writedata(u8 data){
	DIO_WritePin(RS,HIGH);
	DIO_WritePort(LCD_PORT,data);
	DIO_WritePin(EN,HIGH);
	_delay_ms(1);
	DIO_WritePin(EN,LOW);
	_delay_ms(1);
	
}

void LCD_Init(void){
	_delay_ms(50);
	WriteIns(0x38);       /* function set: 8-bit, 2 lines, 5x8 font */
	WriteIns(0x0f);//0x0e   0x0f     display ON, cursor ON, blink ON (0x0e = no blink)
	WriteIns(0x01);       /* clear display */
	_delay_ms(1);
	WriteIns(0x06);       /* entry mode: increment, no shift */
}

#endif




/* Clears the screen and moves the cursor to line 1, cell 1 */
void LCD_Clear(void){
	WriteIns(0x01);
	_delay_ms(1);         /* clear needs about 1.6 ms (WriteIns already waits 1 ms at its end) */
}




/* Writes one character at the cursor position */
void LCD_WriteChar(u8 ch){
	Writedata(ch);
}



/* Writes a string until its end */
void LCD_WriteString(char *str){
	u8 i;
	for(i=0;str[i] != '\0';i++)
	{
		Writedata(str[i]);
	}
}



/* Moves the cursor. line: 1 or 2, cell: 1..16 (1-based) */
void LCD_SetCursor(u8 line,u8 cell){
	switch(line)
	{
		case 1:
		WriteIns(0x80|(cell-1));
		break;
		case 2:
		WriteIns(0x80|0x40|(cell-1));
		break;
	}
}

/* Writes a signed decimal number: digits are collected in reverse, then printed backwards */
void LCD_WriteNumber(s32 num){
	u8 i=0;
	u8 str[10];
	if(num==0)
	{
		LCD_WriteChar('0');
	}
	else
	{
		if(num<0)
		{
			LCD_WriteChar('-');
			num = num*-1;
		}
		while(num){
			str[i] = num%10+'0';
			num = num/10;
			i++;
		}
		for(s8 j=i-1;j>=0;j--)
		{
			Writedata(str[j]);
		}
	}
	
}





/* Writes an 8-bit value as 8 binary digits (always 8, with leading zeros) */
void LCD_WriteBinary(u8 num){
	
	for(s8 i=7;i>=0;i--)
	{
		LCD_WriteChar(((num>>i)&1)+'0');   /* bit i as '0' or '1', MSB first */
	}
}





/* Writes an 8-bit value as 2 hex digits (always 2, with leading zero) */
void LCD_WriteHex(u8 num){
	u8 HN = num>>4;               /* high nibble */
	u8 LN = num&0x0f;             /* low nibble */
	const u8 HEX[16]={'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
	LCD_WriteChar(HEX[HN]);
	LCD_WriteChar(HEX[LN]);
}





/* Stores a custom 5x8 character in CGRAM. location: 0..7, pattern: 8 bytes */
void LCD_CustomChar(u8 location,u8*pattern){
	WriteIns(0x40+location*8);    /* 0x40 = "set CGRAM address", each character takes 8 bytes */
	for(u8 i=0;i<8;i++)
	{
		Writedata(pattern[i]);    /* one pixel row per byte */
	}
	WriteIns(0x80);               /* go back to DDRAM (line 1, cell 1) so normal text works again */
}


/* Moves the cursor to the start of line 1 */
void StartRow1(void){
	WriteIns(0x80);
}


/* Moves the cursor to the start of line 2 */
void StartRow2(void){
	WriteIns(0xc0);
}