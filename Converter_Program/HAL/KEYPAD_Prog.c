/**
 * @file    KEYPAD_Prg.c
 * @brief   4x4 matrix keypad driver
 * @details Rows    : PB4..PB7 (outputs, idle HIGH)
 *          Columns : PD2..PD5 (inputs with internal pull-up, active LOW)
 *          Scan method: drive one row LOW at a time and read the columns.
 *          A pressed key connects its row to its column, so the column reads LOW.
 * Author : mostafa_younis
 * Embedded Software Engineer
 */




#define KEYPAD_PROG   1       /* Makes KEYPAD_Cfg.h define KeysArray in this file only */
#include "StdTypes.h"
#include "DIO_Int.h"
#include "KEYPAD_Int.h"
#include "KEYPAD_Cfg.h"
#define F_CPU    8000000      /* 8 MHz clock, needed by _delay_ms() */
#include <util/delay.h>


/**
 * @brief  Sets all row pins HIGH (idle state, no row selected).
 * @note   Call after DIO_Init(), which sets the rows as outputs
 *         and the columns as inputs with pull-up.
 */

void KEYPAD_Init(void){
	u8 r;
	for(r=0;r<ROW;r++)
	{
		DIO_WritePin(FIRST_OUTPUT+r,HIGH);
	}
	
}

/**
 * @brief  Scans the keypad once (blocking).
 * @return Character of the pressed key, or NO_KEY if none is pressed.
 * @note   If a key is pressed, the function waits until it is released
 *         before returning, so one press gives one result.
 *         If two keys are pressed together, the last one found is returned.
 */
u8 KEYPAD_GetKey(void){
	u8 r,c,key=NO_KEY;            /* default: no key pressed */
	for(r=0;r<ROW;r++)
	{
		DIO_WritePin(FIRST_OUTPUT+r,LOW);        /* select row r (the other rows stay HIGH) */
		for(c=0;c<COL;c++)
		{
			if(DIO_ReadPin(FIRST_INPUT+c)==LOW)      /* column c is LOW -> key (r,c) is pressed */
			{
				key=KeysArray[r][c];               /* look up the character for this key */
				_delay_ms(10);                     /* debounce: wait for the contact to settle */
				while(DIO_ReadPin(FIRST_INPUT+c)==LOW);   /* wait until the key is released */
				_delay_ms(10);                     /* debounce: release bounce */
			}
		}
		DIO_WritePin(FIRST_OUTPUT+r,HIGH);     /* deselect row r, back to idle */
	}
	return key;
}


